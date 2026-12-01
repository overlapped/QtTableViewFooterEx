#include "TableViewWithFooter.h"
#include "TableFooterWidget.h"
#include <QVBoxLayout>
#include <QHeaderView>

TableViewWithFooter::TableViewWithFooter(QWidget *parent)
    : QWidget(parent)
    , m_model(nullptr)
    , m_footerVisible(true)
{
    setupUI();
}

void TableViewWithFooter::setupUI()
{
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // Создаем таблицу
    m_tableView = new QTableView(this);
    m_tableView->setAlternatingRowColors(true);
    m_tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_tableView->setSelectionMode(QAbstractItemView::SingleSelection);
    m_tableView->horizontalHeader()->setStretchLastSection(true);
    m_tableView->verticalHeader()->setVisible(false);

    // Создаем футер
    m_footer = new TableFooterWidget(this);
    m_footer->setVisible(m_footerVisible);

    layout->addWidget(m_tableView);
    layout->addWidget(m_footer);

    // Настраиваем размеры
    setMinimumSize(400, 300);
}

void TableViewWithFooter::setModel(QAbstractTableModel *model)
{
    if (m_model == model)
        return;

    // Отключаем старые сигналы
    if (m_model) {
        disconnect(m_model, nullptr, this, nullptr);
    }

    m_model = model;
    m_tableView->setModel(m_model);

    // Настраиваем футер
    if (m_model) {
        int columns = m_model->columnCount();
        m_footer->setColumnCount(columns);

        // Подключаем сигналы для автоматического обновления
        connectModelSignals();
    }

    // Обновляем футер
    updateFooter();

    emit modelChanged();
}

void TableViewWithFooter::connectModelSignals()
{
    if (!m_model)
        return;

    // Подключаем напрямую к updateFooter(), чтобы виртуальный
    // updateFooterStatistics() вызывался при любом изменении модели.
    // Сигналы с параметрами (rowsInserted и т.д.) можно подключать
    // к слоту без параметров — лишние аргументы игнорируются.
    connect(m_model, &QAbstractTableModel::dataChanged,
            this, &TableViewWithFooter::updateFooter);
    connect(m_model, &QAbstractTableModel::rowsInserted,
            this, &TableViewWithFooter::updateFooter);
    connect(m_model, &QAbstractTableModel::rowsRemoved,
            this, &TableViewWithFooter::updateFooter);
    connect(m_model, &QAbstractTableModel::modelReset,
            this, &TableViewWithFooter::updateFooter);
    connect(m_model, &QAbstractTableModel::layoutChanged,
            this, &TableViewWithFooter::updateFooter);
}

void TableViewWithFooter::setFooterVisible(bool visible)
{
    if (m_footerVisible == visible)
        return;

    m_footerVisible = visible;
    m_footer->setVisible(visible);

    if (visible) {
        updateFooter();
    }
}

void TableViewWithFooter::updateFooter()
{
    if (!m_model)
        return;

    // Обновляем статистику всегда, даже если футер скрыт.
    // Так при показе футера тексты уже актуальны.
    updateFooterStatistics();

    if (m_footerVisible) {
        emit footerUpdated();
    }
}

void TableViewWithFooter::updateFooterStatistics()
{
    // Базовое обновление - только количество строк.
    // Может быть переопределен в наследниках (CustomTableWidget).
    if (!m_model)
        return;

    int totalRows = m_model->rowCount();
    int columns = m_model->columnCount();

    // Синхронизируем число колонок футера с моделью
    if (m_footer->columnCount() != columns) {
        m_footer->setColumnCount(columns);
    }

    QVector<QString> footerTexts(columns);
    if (columns > 0) {
        footerTexts[0] = QString("Всего: %1 строк").arg(totalRows);
    }

    m_footer->setFooterTexts(footerTexts);
}

void TableViewWithFooter::onModelDataChanged()
{
    updateFooter();
}

void TableViewWithFooter::onRowsInserted()
{
    updateFooter();
}

void TableViewWithFooter::onRowsRemoved()
{
    updateFooter();
}

void TableViewWithFooter::onModelReset()
{
    if (m_model) {
        int columns = m_model->columnCount();
        if (m_footer->columnCount() != columns) {
            m_footer->setColumnCount(columns);
        }
    }
    updateFooter();
}

void TableViewWithFooter::setAlternatingRowColors(bool enabled)
{
    m_tableView->setAlternatingRowColors(enabled);
}

void TableViewWithFooter::setSelectionBehavior(QAbstractItemView::SelectionBehavior behavior)
{
    m_tableView->setSelectionBehavior(behavior);
}

void TableViewWithFooter::setSelectionMode(QAbstractItemView::SelectionMode mode)
{
    m_tableView->setSelectionMode(mode);
}

void TableViewWithFooter::applyTheme(Theme theme)
{
    QString styleSheet;

    switch (theme) {
        case DefaultTheme:
            styleSheet = R"(
                QTableView {
                    background-color: white;
                    alternate-background-color: #f9f9f9;
                    selection-background-color: #cce4ff;
                    gridline-color: #e0e0e0;
                }
                QHeaderView::section {
                    background-color: #f0f0f0;
                    padding: 5px;
                    border: none;
                    border-right: 1px solid #e0e0e0;
                    border-bottom: 1px solid #e0e0e0;
                }
            )";
            m_footer->applyStyle(TableFooterWidget::LightStyle);
            break;

        case DarkTheme:
            styleSheet = R"(
                QTableView {
                    background-color: #2b2b2b;
                    alternate-background-color: #323232;
                    selection-background-color: #3e6e8e;
                    gridline-color: #3a3a3a;
                    color: #e0e0e0;
                }
                QHeaderView::section {
                    background-color: #3a3a3a;
                    padding: 5px;
                    border: none;
                    border-right: 1px solid #4a4a4a;
                    border-bottom: 1px solid #4a4a4a;
                    color: #e0e0e0;
                }
            )";
            m_footer->applyStyle(TableFooterWidget::DarkStyle);
            break;

        case BlueTheme:
            styleSheet = R"(
                QTableView {
                    background-color: #f5f9ff;
                    alternate-background-color: #eef3fc;
                    selection-background-color: #cce4ff;
                    gridline-color: #d0e0f0;
                }
                QHeaderView::section {
                    background-color: #e0f0ff;
                    padding: 5px;
                    border: none;
                    border-right: 1px solid #d0e0f0;
                    border-bottom: 1px solid #d0e0f0;
                    color: #0066cc;
                }
            )";
            m_footer->applyStyle(TableFooterWidget::ModernStyle);
            break;
    }

    m_tableView->setStyleSheet(styleSheet);
}