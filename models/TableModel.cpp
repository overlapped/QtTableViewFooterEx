#include "TableModel.h"

TableModel::TableModel(QObject *parent)
    : QAbstractTableModel(parent)
{
    m_headers = QStringList({"ID", "Имя", "Возраст", "Город", "Зарплата"});
}

int TableModel::rowCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_data.size();
}

int TableModel::columnCount(const QModelIndex &parent) const
{
    if (parent.isValid())
        return 0;
    return m_headers.size();
}

QVariant TableModel::data(const QModelIndex &index, int role) const
{
    if (!index.isValid())
        return QVariant();
        
    if (index.row() >= m_data.size() || index.column() >= m_headers.size())
        return QVariant();
    
    if (role == Qt::DisplayRole || role == Qt::EditRole) {
        if (index.column() < m_data[index.row()].size())
            return m_data[index.row()][index.column()];
    }
    
    return QVariant();
}

QVariant TableModel::headerData(int section, Qt::Orientation orientation, int role) const
{
    if (role != Qt::DisplayRole)
        return QVariant();
        
    if (orientation == Qt::Horizontal && section < m_headers.size()) {
        return m_headers[section];
    }
    
    return QVariant();
}

void TableModel::addRow(const QVector<QVariant> &row)
{
    beginInsertRows(QModelIndex(), m_data.size(), m_data.size());
    m_data.append(row);
    endInsertRows();
}

void TableModel::setData(const QVector<QVector<QVariant>> &data)
{
    beginResetModel();
    m_data = data;
    endResetModel();
}

void TableModel::clear()
{
    beginResetModel();
    m_data.clear();
    endResetModel();
}

QVector<double> TableModel::getColumnAverages(const QVector<int> &columns) const
{
    QVector<double> averages;
    
    for (int col : columns) {
        double sum = 0;
        int count = 0;
        
        for (const auto &row : m_data) {
            if (col < row.size()) {
                bool ok;
                double value = row[col].toDouble(&ok);
                if (ok) {
                    sum += value;
                    count++;
                }
            }
        }
        
        averages.append(count > 0 ? sum / count : 0);
    }
    
    return averages;
}
