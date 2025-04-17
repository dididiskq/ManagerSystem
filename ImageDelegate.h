#ifndef IMAGEDELEGATE_H
#define IMAGEDELEGATE_H
#include <QStyledItemDelegate>
#include <QLabel>
#include <QPainter>
#include <QFileDialog>
#include <QBuffer>
#include<QEvent>
#include<QMouseEvent>
class ImageDelegate : public QStyledItemDelegate
{
public:
    explicit ImageDelegate(QObject* parent = nullptr)
        : QStyledItemDelegate(parent) {}

    QWidget* createEditor(QWidget* parent,
                          const QStyleOptionViewItem &,
                          const QModelIndex &) const override
    {
        QLabel* editor = new QLabel(parent);
        return editor;
    }

    void setModelData(QWidget* editor,
                      QAbstractItemModel* model,
                      const QModelIndex & index) const override
    {
        if (QLabel* label = qobject_cast<QLabel*>(editor)) {
            QByteArray imageData;
            QPixmap pixmap = label->pixmap(Qt::ReturnByValue);
            if (!pixmap.isNull()) {
                QBuffer buffer(&imageData);
                buffer.open(QIODevice::WriteOnly);
                pixmap.save(&buffer, "PNG");
            }
            model->setData(index, imageData, Qt::UserRole);
        }
    }

    void paint(QPainter* painter,
               const QStyleOptionViewItem & option,
               const QModelIndex & index) const override
    {
        QByteArray imageData = index.data(Qt::UserRole).toByteArray();
        if (imageData.isEmpty())
        {
            QStyledItemDelegate::paint(painter, option, index);
            return;
        }

        QPixmap pixmap;
        pixmap.loadFromData(imageData);
        if (pixmap.isNull())
        {
            QStyledItemDelegate::paint(painter, option, index);
            return;
        }

        QRect rect = option.rect;
        QPixmap scaledPixmap = pixmap.scaled(rect.size(),
                                             Qt::KeepAspectRatio,
                                             Qt::SmoothTransformation);
        painter->drawPixmap(rect, scaledPixmap);
    }

    bool editorEvent(QEvent* event,
                     QAbstractItemModel* model,
                     const QStyleOptionViewItem & option,
                     const QModelIndex & index) override
    {
        if (event->type() == QEvent::MouseButtonDblClick)
        {
            QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
            if (mouseEvent->button() == Qt::LeftButton)
            {
                QString imagePath = QFileDialog::getOpenFileName(
                    nullptr,
                    "选择图片",
                    "",
                    "图片文件 (*.png *.jpg *.bmp)"
                    );

                if (!imagePath.isEmpty())
                {
                    QFile file(imagePath);
                    if (file.open(QIODevice::ReadOnly))
                    {
                        QByteArray imageData = file.readAll();
                        file.close();
                        model->setData(index, imageData, Qt::UserRole);
                    }
                }
                return true;
            }
        }
        return QStyledItemDelegate::editorEvent(event, model, option, index);
    }
};
#endif // IMAGEDELEGATE_H
