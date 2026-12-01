#ifndef TABLEVIEWWITHFOOTER_H
#define TABLEVIEWWITHFOOTER_H

#include <QWidget>
#include <QTableView>
#include <QAbstractTableModel>

class TableFooterWidget;

class TableViewWithFooter : public QWidget
{
    Q_OBJECT
    Q_PROPERTY(QAbstractTableModel* model READ model WRITE setModel)
    Q_PROPERTY(bool footerVisible READ isFooterVisible WRITE setFooterVisible)

public:
    explicit TableViewWithFooter(QWidget *parent = nullptr);
    
    // Работа с моделью
    void setModel(QAbstractTableModel *model);
    QAbstractTableModel* model() const { return m_model; }
    
    // Доступ к таблице для дополнительной настройки
    QTableView* tableView() const { return m_tableView; }
    TableFooterWidget* footer() const { return m_footer; }
    
    // Настройка футера
    void setFooterVisible(bool visible);
    bool isFooterVisible() const { return m_footerVisible; }
    
    // Обновление футера с автоматическим расчетом статистики
    void updateFooter();
    
    // Настройка внешнего вида
    void setAlternatingRowColors(bool enabled);
    void setSelectionBehavior(QAbstractItemView::SelectionBehavior behavior);
    void setSelectionMode(QAbstractItemView::SelectionMode mode);
    
    // Предустановленные стили для всего виджета
    enum Theme {
        DefaultTheme,
        DarkTheme,
        BlueTheme
    };
    void applyTheme(Theme theme);
    
signals:
    void footerUpdated();
    void modelChanged();

protected:
    // Виртуальный метод для переопределения в наследниках
    virtual void updateFooterStatistics();
    
    QTableView *m_tableView;
    TableFooterWidget *m_footer;
    QAbstractTableModel *m_model;
    bool m_footerVisible;

private slots:
    void onModelDataChanged();
    void onRowsInserted();
    void onRowsRemoved();
    void onModelReset();

private:
    void setupUI();
    void connectModelSignals();
};

#endif // TABLEVIEWWITHFOOTER_H