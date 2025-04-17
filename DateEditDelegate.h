#ifndef DATEEDITDELEGATE_H
#define DATEEDITDELEGATE_H
#include <QDateEdit>
#include <QStyledItemDelegate>

class DateEditDelegate : public QStyledItemDelegate
{
public:
    explicit DateEditDelegate(QObject* parent = nullptr)
        : QStyledItemDelegate(parent) {}

    QWidget* createEditor(QWidget* parent,
                          const QStyleOptionViewItem &,
                          const QModelIndex &) const override
    {
        QDateEdit* editor = new QDateEdit(parent);
        editor->setDisplayFormat("yyyy-MM-dd");  // 原图拼写
        editor->setCalendarPopup(true);          // 启用日历弹出
        return editor;
    }

    void setModelData(QWidget* editor,
                      QAbstractItemModel* model,
                      const QModelIndex & index) const override
    {
        QDateEdit* dateEdit = qobject_cast<QDateEdit*>(editor);
        if (dateEdit) {
            model->setData(index,
                           dateEdit->date().toString("yyyy-MM-dd"),
                           Qt::EditRole);
        }
    }
};

#endif // DATEEDITDELEGATE_H
