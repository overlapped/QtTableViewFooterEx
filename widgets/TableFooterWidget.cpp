#include "TableFooterWidget.h"
#include <QLabel>
#include <QHBoxLayout>
#include <QPainter>
#include <QStyleOption>

TableFooterWidget::TableFooterWidget(QWidget *parent)
    : QWidget(parent)
    , m_layout(nullptr)
    , m_backgroundColor(QBrush(QColor(240, 240, 240)))
    , m_textColor(QBrush(QColor(0, 0, 0)))
    , m_useCustomStyle(false)
{
    m_font.setBold(true);
    m_font.setPointSize(9);
    
    m_layout = new QHBoxLayout(this);
    m_layout->setContentsMargins(0, 0, 0, 0);
    m_layout->setSpacing(0);
    
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    setMinimumHeight(30);
    
    // Применяем стиль по умолчанию
    applyStyle(LightStyle);
}

void TableFooterWidget::setColumnCount(int columns)
{
    // Очищаем существующие лейблы
    for (auto label : m_labels) {
        m_layout->removeWidget(label);
        delete label;
    }
    m_labels.clear();
    
    // Создаем новые лейблы
    for (int i = 0; i < columns; ++i) {
        QLabel *label = new QLabel(this);
        label->setAlignment(Qt::AlignCenter);
        label->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
        label->setTextFormat(Qt::PlainText);
        label->setWordWrap(false);
        
        m_labels.append(label);
        m_layout->addWidget(label);
    }
    
    updateLayout();
    applyStyleSheet();
}

void TableFooterWidget::setFooterText(int column, const QString &text)
{
    if (column >= 0 && column < m_labels.size()) {
        m_labels[column]->setText(text);
        emit footerChanged();
    }
}

void TableFooterWidget::setFooterTexts(const QVector<QString> &texts)
{
    int count = qMin(texts.size(), m_labels.size());
    for (int i = 0; i < count; ++i) {
        m_labels[i]->setText(texts[i]);
    }
    emit footerChanged();
}

void TableFooterWidget::clear()
{
    for (auto label : m_labels) {
        label->clear();
    }
    emit footerChanged();
}

void TableFooterWidget::setBackgroundColor(const QBrush &color)
{
    m_backgroundColor = color;
    if (!m_useCustomStyle) {
        applyStyleSheet();
    }
}

void TableFooterWidget::setTextColor(const QBrush &color)
{
    m_textColor = color;
    if (!m_useCustomStyle) {
        applyStyleSheet();
    }
}

void TableFooterWidget::setFont(const QFont &font)
{
    m_font = font;
    for (auto label : m_labels) {
        label->setFont(m_font);
    }
}

void TableFooterWidget::setStyle(const QString &styleSheet)
{
    m_customStyleSheet = styleSheet;
    m_useCustomStyle = true;
    setStyleSheet(m_customStyleSheet);
}

void TableFooterWidget::applyStyle(Style style)
{
    m_useCustomStyle = false;
    
    switch (style) {
        case LightStyle:
            m_backgroundColor = QBrush(QColor(248, 248, 248));
            m_textColor = QBrush(QColor(0, 0, 0));
            break;
            
        case DarkStyle:
            m_backgroundColor = QBrush(QColor(45, 45, 45));
            m_textColor = QBrush(QColor(255, 255, 255));
            break;
            
        case HighlightStyle:
            m_backgroundColor = QBrush(QColor(255, 220, 150));
            m_textColor = QBrush(QColor(200, 0, 0));
            m_font.setBold(true);
            break;
            
        case ModernStyle:
            m_backgroundColor = QBrush(QColor(230, 240, 250));
            m_textColor = QBrush(QColor(0, 100, 200));
            m_font.setBold(true);
            break;
            
        case CompactStyle:
            m_backgroundColor = QBrush(QColor(240, 240, 240));
            m_textColor = QBrush(QColor(100, 100, 100));
            m_font.setBold(false);
            m_font.setPointSize(8);
            setMinimumHeight(25);
            break;
    }
    
    applyStyleSheet();
}

void TableFooterWidget::updateLayout()
{
    // Обновляем растяжение для выравнивания с таблицей
    if (!m_labels.isEmpty()) {
        // Последний столбец может растягиваться
        m_labels.last()->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Preferred);
    }
}

void TableFooterWidget::applyStyleSheet()
{
    QString styleSheet = QString(
        "QLabel {"
        "  background-color: %1;"
        "  color: %2;"
        "  padding: 5px;"
        "  border-top: 1px solid #c0c0c0;"
        "  font-weight: %3;"
        "}"
        "QLabel:last-child {"
        "  border-right: none;"
        "}"
    ).arg(m_backgroundColor.color().name())
     .arg(m_textColor.color().name())
     .arg(m_font.bold() ? "bold" : "normal");
    
    setStyleSheet(styleSheet);
    
    for (auto label : m_labels) {
        label->setFont(m_font);
    }
}

void TableFooterWidget::paintEvent(QPaintEvent *event)
{
    QWidget::paintEvent(event);
    
    // Рисуем разделительную линию сверху
    QPainter painter(this);
    painter.setPen(QPen(QColor(200, 200, 200), 1));
    painter.drawLine(0, 0, width(), 0);
}