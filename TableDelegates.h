#ifndef TABLEDELEGATES_H
#define TABLEDELEGATES_H
#include<QComboBox>
#include<QStyledItemDelegate>

class ComboBoxDelegate: public QStyledItemDelegate
{
    Q_OBJECT
public:
    ComboBoxDelegate(QObject* parent = nullptr): QStyledItemDelegate(parent){}

    //设置下拉菜单的选项
    void setItems(const QStringList& items)
    {
        m_items = items;
    }
    //创建编辑器
    QWidget * createEditor(QWidget* parent, const QStyleOptionViewItem& option, const QModelIndex& index) const override
    {
        Q_UNUSED(option);
        Q_UNUSED(index);

        QComboBox* editor = new QComboBox(parent);
        editor->addItems(m_items);
        return editor;
    }
    //设置模型数据
    void setModelData(QWidget* editor, QAbstractItemModel* model, const QModelIndex& index) const override
    {
        QComboBox* comboBox = static_cast<QComboBox*>(editor);
        QString value = comboBox->currentText();
        model->setData(index, value, Qt::EditRole);
    }


    QStringList m_items; //存储下拉菜单的选项

};

#endif // TABLEDELEGATES_H
