#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

class TableModel;
class TableViewWithFooter;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void addRow();
    void removeRow();
    void toggleFooter();
    void changeTheme(int index);
    void updateCustomFooter();

private:
    void setupUI();
    void setupConnections();
    void generateSampleData();
    
    TableViewWithFooter *m_tableWidget;
    TableModel *m_model;
};

#endif // MAINWINDOW_H