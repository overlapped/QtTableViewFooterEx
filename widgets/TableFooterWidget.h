#ifndef TABLEFOOTERWIDGET_H
#define TABLEFOOTERWIDGET_H

#include <QWidget>
#include <QVector>
#include <QString>
#include <QBrush>
#include <QFont>

class QLabel;
class QHBoxLayout;

class TableFooterWidget : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QBrush backgroundColor READ backgroundColor WRITE setBackgroundColor)
    Q_PROPERTY(QBrush textColor READ textColor WRITE setTextColor)
    Q_PROPERTY(QFont font READ font WRITE setFont)

public:
    explicit TableFooterWidget(QWidget *parent = nullptr);
    
    // Настройка внешнего вида
    void setColumnCount(int columns);
    void setFooterText(int column, const QString &text);
    void setFooterTexts(const QVector<QString> &texts);
    void clear();
    
    // Стилизация
    void setBackgroundColor(const QBrush &color);
    void setTextColor(const QBrush &color);
    void setFont(const QFont &font);
    void setStyle(const QString &styleSheet);
    
    // Получение текущих настроек
    QBrush backgroundColor() const { return m_backgroundColor; }
    QBrush textColor() const { return m_textColor; }
    QFont font() const { return m_font; }
    int columnCount() const { return m_labels.size(); }
    
    // Предустановленные стили
    enum Style {
        LightStyle,
        DarkStyle,
        HighlightStyle,
        ModernStyle,
        CompactStyle
    };
    void applyStyle(Style style);
    
signals:
    void footerChanged();

protected:
    void paintEvent(QPaintEvent *event) override;

private:
    void updateLayout();
    void applyStyleSheet();
    
    QVector<QLabel*> m_labels;
    QHBoxLayout *m_layout;
    
    QBrush m_backgroundColor;
    QBrush m_textColor;
    QFont m_font;
    QString m_customStyleSheet;
    bool m_useCustomStyle;
};

#endif // TABLEFOOTERWIDGET_H