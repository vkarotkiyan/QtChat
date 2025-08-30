#ifndef TABLEMODEL_H
#define TABLEMODEL_H

#include <QObject>
#include <QSqlTableModel>
#include <QSqlRelationalTableModel>
#include <QStyledItemDelegate>
#include <QComboBox>

class TableModel_U : public QSqlTableModel { // Модель для пользователей
    Q_OBJECT
public:
    explicit TableModel_U(QObject *parent = 0,  const QSqlDatabase &db = QSqlDatabase());
    QVariant data(const QModelIndex &idx, int role) const override; //
private:
    QMap<int, QString> m_userStatus;
};


class TableModel_M : public QSqlQueryModel { // Модель для сообщений
    Q_OBJECT
public:
    explicit TableModel_M(QObject *parent = 0,  const QSqlDatabase &db = QSqlDatabase());
    QVariant data(const QModelIndex &idx, int role) const override;
};


class ComboBoxDelegate : public QStyledItemDelegate{
public:
    explicit ComboBoxDelegate(QObject *parent = nullptr) : QStyledItemDelegate(parent) {}
    QWidget *createEditor(QWidget *parent, const QStyleOptionViewItem &option, const QModelIndex &index) const override    {
        QComboBox *editor = new QComboBox(parent);
        editor->addItem("Admin", 1);
        editor->addItem("Ordinary", 0);
        editor->addItem("Blocked", -1);
        return editor;
    }
    void setEditorData(QWidget *editor, const QModelIndex &index) const override{
        QComboBox *combo = static_cast<QComboBox*>(editor);
        int value = index.model()->data(index, Qt::EditRole).toInt();
        combo->setCurrentIndex(combo->findData(value));
    }
    void setModelData(QWidget *editor, QAbstractItemModel *model, const QModelIndex &index) const override{
        QComboBox *combo = static_cast<QComboBox*>(editor);
        int value = combo->itemData(combo->currentIndex()).toInt();
        model->setData(index, value, Qt::EditRole);
    }
};

#endif // TABLEMODEL_H
