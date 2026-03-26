/********************************************************************************
** Form generated from reading UI file 'MainWindow.ui'
**
** Created by: Qt User Interface Compiler version 6.9.3
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <FinancialWidget.h>
#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QSpacerItem>
#include <QtWidgets/QStackedWidget>
#include <QtWidgets/QToolButton>
#include <QtWidgets/QVBoxLayout>
#include <QtWidgets/QWidget>
#include <ScheduleWidget.h>
#include <studentInfoWidget.h>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QHBoxLayout *horizontalLayout;
    QWidget *widget;
    QVBoxLayout *verticalLayout;
    QToolButton *btnStudentInfo;
    QToolButton *btnSchedule;
    QToolButton *btnFinance;
    QToolButton *btnHonor;
    QToolButton *btnSystemSetting;
    QSpacerItem *verticalSpacer;
    QStackedWidget *stackedWidget;
    StudentInfoWidget *pageStudentInfo;
    ScheduleWidget *pageSchedule;
    FinancialWidget *pageFinance;
    QWidget *pageHonor;
    QPushButton *pushButton_2;
    QWidget *pageSystemSetting;
    QPushButton *pushButton;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(926, 756);
        MainWindow->setStyleSheet(QString::fromUtf8(""));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        horizontalLayout = new QHBoxLayout(centralwidget);
        horizontalLayout->setObjectName("horizontalLayout");
        horizontalLayout->setContentsMargins(0, 2, 0, 2);
        widget = new QWidget(centralwidget);
        widget->setObjectName("widget");
        widget->setMinimumSize(QSize(100, 0));
        widget->setMaximumSize(QSize(100, 16777215));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName("verticalLayout");
        verticalLayout->setContentsMargins(0, 2, 0, 2);
        btnStudentInfo = new QToolButton(widget);
        btnStudentInfo->setObjectName("btnStudentInfo");
        btnStudentInfo->setMinimumSize(QSize(80, 80));
        btnStudentInfo->setCheckable(true);

        verticalLayout->addWidget(btnStudentInfo);

        btnSchedule = new QToolButton(widget);
        btnSchedule->setObjectName("btnSchedule");
        btnSchedule->setMinimumSize(QSize(80, 80));
        btnSchedule->setCheckable(true);

        verticalLayout->addWidget(btnSchedule);

        btnFinance = new QToolButton(widget);
        btnFinance->setObjectName("btnFinance");
        btnFinance->setMinimumSize(QSize(80, 80));
        btnFinance->setCheckable(true);

        verticalLayout->addWidget(btnFinance);

        btnHonor = new QToolButton(widget);
        btnHonor->setObjectName("btnHonor");
        btnHonor->setMinimumSize(QSize(80, 80));
        btnHonor->setCheckable(true);

        verticalLayout->addWidget(btnHonor);

        btnSystemSetting = new QToolButton(widget);
        btnSystemSetting->setObjectName("btnSystemSetting");
        btnSystemSetting->setMinimumSize(QSize(80, 80));
        btnSystemSetting->setCheckable(true);

        verticalLayout->addWidget(btnSystemSetting);

        verticalSpacer = new QSpacerItem(20, 109, QSizePolicy::Policy::Minimum, QSizePolicy::Policy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        horizontalLayout->addWidget(widget);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName("stackedWidget");
        pageStudentInfo = new StudentInfoWidget();
        pageStudentInfo->setObjectName("pageStudentInfo");
        stackedWidget->addWidget(pageStudentInfo);
        pageSchedule = new ScheduleWidget();
        pageSchedule->setObjectName("pageSchedule");
        stackedWidget->addWidget(pageSchedule);
        pageFinance = new FinancialWidget();
        pageFinance->setObjectName("pageFinance");
        stackedWidget->addWidget(pageFinance);
        pageHonor = new QWidget();
        pageHonor->setObjectName("pageHonor");
        pushButton_2 = new QPushButton(pageHonor);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setGeometry(QRect(340, 300, 80, 23));
        stackedWidget->addWidget(pageHonor);
        pageSystemSetting = new QWidget();
        pageSystemSetting->setObjectName("pageSystemSetting");
        pushButton = new QPushButton(pageSystemSetting);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(370, 270, 80, 23));
        stackedWidget->addWidget(pageSystemSetting);

        horizontalLayout->addWidget(stackedWidget);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(2);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        btnStudentInfo->setText(QCoreApplication::translate("MainWindow", "\345\255\246\345\221\230\344\277\241\346\201\257", nullptr));
        btnSchedule->setText(QCoreApplication::translate("MainWindow", "\350\257\276\347\250\213\345\256\211\346\216\222", nullptr));
        btnFinance->setText(QCoreApplication::translate("MainWindow", "\350\264\242\345\212\241", nullptr));
        btnHonor->setText(QCoreApplication::translate("MainWindow", "\350\215\243\350\252\211\345\242\231", nullptr));
        btnSystemSetting->setText(QCoreApplication::translate("MainWindow", "\347\263\273\347\273\237\350\256\276\347\275\256", nullptr));
        pushButton_2->setText(QCoreApplication::translate("MainWindow", "3", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "4", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
