#ifndef STUDENTINFOWIDGET_H
#define STUDENTINFOWIDGET_H

#include <QWidget>
#include<QByteArray>
#include<QTableWidgetItem>
namespace Ui {
class StudentInfoWidget;
}
class QGroupBox;
class StudentInfoWidget : public QWidget
{
    Q_OBJECT

public:
    explicit StudentInfoWidget(QWidget *parent = nullptr);
    ~StudentInfoWidget();

private slots:
    void on_btnAdd_clicked();

    void on_btnDeleteLine_clicked();

    void on_btnDeleteItem_clicked();

    void handleItemChanged(QTableWidgetItem* item);

private:
    void refreshTable();
    QGroupBox* createFormGroup();
    QGroupBox* createPhotoGroup();
    void handleDialogAccepted(QGroupBox* form, QGroupBox* photo);
    QByteArray photoData;
private:
    Ui::StudentInfoWidget *ui;
};

#endif // STUDENTINFOWIDGET_H
