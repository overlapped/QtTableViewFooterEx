#include "MainWindow.h"
#include "widgets/TableViewWithFooter.h"
#include "widgets/TableFooterWidget.h"
#include "models/TableModel.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QComboBox>
#include <QLabel>
#include <QMessageBox>
#include <QDateTime>

class CustomTableWidget : public TableViewWithFooter
{
public:
    explicit CustomTableWidget(QWidget *parent = nullptr) : TableViewWithFooter(parent) {}
    
protected:
    void updateFooterStatistics() override
    {
        if (!model()) return;
        
        TableModel *tableModel = dynamic_cast<TableModel*>(model());
        if (!tableModel) return;
        
        int totalRows = tableModel->getTotalRows();
        int columns = model()->columnCount();
        
        // Получаем средние значения для столбцов 2 (возраст) и 4 (зарплата)
        QVector<int> columnsToAverage = {2, 4};
        QVector<double> averages = tableModel->getColumnAverages(columnsToAverage);
        
        QVector<QString> footerTexts(columns);
        footerTexts[0] = QString("Всего: %1 строк").arg(totalRows);
        
        if (averages.size() > 0)
            footerTexts[2] = QString("Ср. возраст: %1").arg(averages[0], 0, 'f', 1);
        
        if (averages.size() > 1)
            footerTexts[4] = QString("Ср. зарплата: %1").arg(averages[1], 0, 'f', 0);
        
        footer()->setFooterTexts(footerTexts);
    }
};

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    setupConnections();
    generateSampleData();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
    
    // Создаем модель
    m_model = new TableModel(this);
    
    // Создаем таблицу с футером
    m_tableWidget = new CustomTableWidget(this);
    m_tableWidget->setModel(m_model);
    m_tableWidget->applyTheme(TableViewWithFooter::DefaultTheme);
    
    // Панель управления
    QHBoxLayout *controlLayout = new QHBoxLayout();
    
    QPushButton *addButton = new QPushButton("Добавить строку", this);
    QPushButton *removeButton = new QPushButton("Удалить строку", this);
    QPushButton *toggleFooterButton = new QPushButton("Скрыть/Показать футер", this);
    
    QLabel *themeLabel = new QLabel("Тема:", this);
    QComboBox *themeCombo = new QComboBox(this);
    themeCombo->addItem("Стандартная");
    themeCombo->addItem("Темная");
    themeCombo->addItem("Синяя");
    
    QPushButton *customFooterButton = new QPushButton("Обновить футер", this);
    
    controlLayout->addWidget(addButton);
    controlLayout->addWidget(removeButton);
    controlLayout->addWidget(toggleFooterButton);
    controlLayout->addWidget(themeLabel);
    controlLayout->addWidget(themeCombo);
    controlLayout->addWidget(customFooterButton);
    controlLayout->addStretch();
    
    mainLayout->addWidget(m_tableWidget);
    mainLayout->addLayout(controlLayout);
    
    resize(900, 600);
    setWindowTitle("Таблица с футером - Компонентный подход");
    
    // Сохраняем указатели для слотов
    connect(addButton, &QPushButton::clicked, this, &MainWindow::addRow);
    connect(removeButton, &QPushButton::clicked, this, &MainWindow::removeRow);
    connect(toggleFooterButton, &QPushButton::clicked, this, &MainWindow::toggleFooter);
    connect(themeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::changeTheme);
    connect(customFooterButton, &QPushButton::clicked, this, &MainWindow::updateCustomFooter);
}

void MainWindow::setupConnections()
{
    // Дополнительные подключения при необходимости
}

void MainWindow::generateSampleData()
{
    QVector<QVector<QVariant>> sampleData = {
        {1, "Иван Петров", 25, "Москва", 75000},
        {2, "Мария Сидорова", 30, "Санкт-Петербург", 85000},
        {3, "Алексей Смирнов", 28, "Новосибирск", 65000},
        {4, "Елена Козлова", 35, "Екатеринбург", 95000},
        {5, "Дмитрий Иванов", 42, "Казань", 110000}
    };
    
    m_model->setData(sampleData);
}

void MainWindow::addRow()
{
    int newId = m_model->getTotalRows() + 1;
    QVector<QVariant> newRow = {
        newId,
        QString("Новый пользователь %1").arg(newId),
        25 + (newId % 20),
        QString("Город %1").arg(newId % 5 + 1),
        50000 + (newId * 5000)
    };
    
    m_model->addRow(newRow);
}

void MainWindow::removeRow()
{
    QModelIndex currentIndex = m_tableWidget->tableView()->currentIndex();
    if (!currentIndex.isValid()) {
        QMessageBox::information(this, "Информация", 
                                "Пожалуйста, выберите строку для удаления");
        return;
    }
    
    int row = currentIndex.row();
    QMessageBox::StandardButton reply = QMessageBox::question(
        this, "Подтверждение", 
        "Удалить выбранную строку?",
        QMessageBox::Yes | QMessageBox::No
    );
    
    if (reply == QMessageBox::Yes) {
        QVector<QVector<QVariant>> currentData;
        for (int i = 0; i < m_model->getTotalRows(); ++i) {
            if (i != row) {
                QVector<QVariant> rowData;
                for (int j = 0; j < m_model->columnCount(); ++j) {
                    QModelIndex idx = m_model->index(i, j);
                    rowData << m_model->data(idx);
                }
                currentData << rowData;
            }
        }
        m_model->setData(currentData);
    }
}

void MainWindow::toggleFooter()
{
    m_tableWidget->setFooterVisible(!m_tableWidget->isFooterVisible());
}

void MainWindow::changeTheme(int index)
{
    switch (index) {
        case 0:
            m_tableWidget->applyTheme(TableViewWithFooter::DefaultTheme);
            break;
        case 1:
            m_tableWidget->applyTheme(TableViewWithFooter::DarkTheme);
            break;
        case 2:
            m_tableWidget->applyTheme(TableViewWithFooter::BlueTheme);
            break;
    }
}

void MainWindow::updateCustomFooter()
{
    // Пример ручного обновления футера с произвольной информацией
    auto footer = m_tableWidget->footer();
    if (footer) {
        footer->setFooterText(0, "Пользовательская информация");
        footer->setFooterText(2, QDateTime::currentDateTime().toString("hh:mm:ss"));
        footer->setFooterText(4, "Обновлено");
    }
}