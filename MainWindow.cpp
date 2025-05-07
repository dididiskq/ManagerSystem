#include "MainWindow.h"
#include "./ui_MainWindow.h"
#include<QButtonGroup>
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    QButtonGroup* btnGp = new QButtonGroup(this);
    btnGp->addButton(ui->btnStudentInfo, 0);
    btnGp->addButton(ui->btnSchedule, 1);
    btnGp->addButton(ui->btnFinance, 2);
    btnGp->addButton(ui->btnHonor, 3);
    btnGp->addButton(ui->btnSystemSetting, 4);
    connect(btnGp, &QButtonGroup::idClicked, ui->stackedWidget, &QStackedWidget::setCurrentIndex);
    ui->stackedWidget->setCurrentIndex(0);

}

MainWindow::~MainWindow()
{
    delete ui;
}
