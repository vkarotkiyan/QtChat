#include "tablemodel.h"

#include <QColor>
#include <QDateTime>
#include <Qsqlquery>

// Переопределение модели для отображения пользователей
TableModel_U::TableModel_U(QObject *parent, const QSqlDatabase &db) : QSqlTableModel(parent){
    m_userStatus[1] = tr("Admin");
    m_userStatus[0] = tr("Ordinary");
    m_userStatus[-1] = tr("Blocked");
}

QVariant TableModel_U::data(const QModelIndex &idx, int role) const{
    if (role == Qt::DisplayRole && idx.isValid()) {
        int column = idx.column();
        if (column == 4) {
            int value = QSqlTableModel::data(idx, Qt::DisplayRole).toInt();
            if (m_userStatus.contains(value)) {
                return m_userStatus.value(value);
            }
        }
    }
    if (role == Qt::BackgroundRole){
        if (QSqlTableModel::data(this->index(idx.row(), 5)).toInt() > 0) {
            return QColor(204,255,204);
        }
        if (QSqlTableModel::data(this->index(idx.row(), 4)).toInt() == -1){
            return QColor(255,204,204);
        }
        if (idx.row()%2 == 0){
            return QColor(238,238,238);
        } else {
            return QColor(255,255,255);
        }
    }
    return QSqlTableModel::data(idx, role);
}


// Переопределение модели для отображения сообщений
TableModel_M::TableModel_M(QObject *parent, const QSqlDatabase &db) : QSqlQueryModel(parent){}

QVariant TableModel_M::data(const QModelIndex &idx, int role) const{
    if (role == Qt::BackgroundRole){
        if (idx.row()%2 == 0){
            return QColor(238,238,238);
        } else {
            return QColor(255,255,255);
        }
    }
    if (role == Qt::DisplayRole && idx.isValid()) {
        int column = idx.column();
        if (column == 5) {
            qint64 timestamp = QSqlQueryModel::data(idx, Qt::DisplayRole).toLongLong();
            QDateTime dateTime = QDateTime::fromSecsSinceEpoch(timestamp);
            return dateTime.toString("dd.MM.yyyy HH:mm:ss");
        }
    }
    return QSqlQueryModel::data(idx, role);
}
