#ifndef TABLEMODEL_H
#define TABLEMODEL_H

#include <QAbstractTableModel>
#include <QVector>

class TableModel : public QAbstractTableModel
{
    Q_OBJECT

public:
    explicit TableModel(QObject *parent = nullptr);
    
    int rowCount(const QModelIndex &parent = QModelIndex()) const override;
    int columnCount(const QModelIndex &parent = QModelIndex()) const override;
    QVariant data(const QModelIndex &index, int role = Qt::DisplayRole) const override;
    QVariant headerData(int section, Qt::Orientation orientation, int role = Qt::DisplayRole) const override;
    
    void addRow(const QVector<QVariant> &row);
    void setData(const QVector<QVector<QVariant>> &data);
    void clear();
    
    // Утилиты для статистики
    int getTotalRows() const { return m_data.size(); }
    QVector<double> getColumnAverages(const QVector<int> &columns) const;
    
private:
    QVector<QVector<QVariant>> m_data;
    QStringList m_headers;
};

#endif // TABLEMODEL_H