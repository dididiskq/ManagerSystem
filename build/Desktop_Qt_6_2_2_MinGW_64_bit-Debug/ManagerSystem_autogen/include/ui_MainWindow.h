/********************************************************************************
** Form generated from reading UI file 'MainWindow.ui'
**
** Created by: Qt User Interface Compiler version 6.2.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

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
    QWidget *pageStudentInfo;
    QPushButton *pushButton_5;
    QWidget *pageSchedule;
    QPushButton *pushButton_4;
    QWidget *pageFinance;
    QPushButton *pushButton_3;
    QWidget *pageHonor;
    QPushButton *pushButton_2;
    QWidget *pageSystemSetting;
    QPushButton *pushButton;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName(QString::fromUtf8("MainWindow"));
        MainWindow->resize(800, 600);
        MainWindow->setStyleSheet(QString::fromUtf8(""));
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        horizontalLayout = new QHBoxLayout(centralwidget);
        horizontalLayout->setObjectName(QString::fromUtf8("horizontalLayout"));
        horizontalLayout->setContentsMargins(0, 2, 0, 2);
        widget = new QWidget(centralwidget);
        widget->setObjectName(QString::fromUtf8("widget"));
        widget->setMinimumSize(QSize(100, 0));
        widget->setMaximumSize(QSize(100, 16777215));
        verticalLayout = new QVBoxLayout(widget);
        verticalLayout->setObjectName(QString::fromUtf8("verticalLayout"));
        verticalLayout->setContentsMargins(0, 2, 0, 2);
        btnStudentInfo = new QToolButton(widget);
        btnStudentInfo->setObjectName(QString::fromUtf8("btnStudentInfo"));
        btnStudentInfo->setMinimumSize(QSize(80, 80));
        btnStudentInfo->setCheckable(true);

        verticalLayout->addWidget(btnStudentInfo);

        btnSchedule = new QToolButton(widget);
        btnSchedule->setObjectName(QString::fromUtf8("btnSchedule"));
        btnSchedule->setMinimumSize(QSize(80, 80));
        btnSchedule->setCheckable(true);

        verticalLayout->addWidget(btnSchedule);

        btnFinance = new QToolButton(widget);
        btnFinance->setObjectName(QString::fromUtf8("btnFinance"));
        btnFinance->setMinimumSize(QSize(80, 80));
        btnFinance->setCheckable(true);

        verticalLayout->addWidget(btnFinance);

        btnHonor = new QToolButton(widget);
        btnHonor->setObjectName(QString::fromUtf8("btnHonor"));
        btnHonor->setMinimumSize(QSize(80, 80));
        btnHonor->setCheckable(true);

        verticalLayout->addWidget(btnHonor);

        btnSystemSetting = new QToolButton(widget);
        btnSystemSetting->setObjectName(QString::fromUtf8("btnSystemSetting"));
        btnSystemSetting->setMinimumSize(QSize(80, 80));
        btnSystemSetting->setCheckable(true);

        verticalLayout->addWidget(btnSystemSetting);

        verticalSpacer = new QSpacerItem(20, 109, QSizePolicy::Minimum, QSizePolicy::Expanding);

        verticalLayout->addItem(verticalSpacer);


        horizontalLayout->addWidget(widget);

        stackedWidget = new QStackedWidget(centralwidget);
        stackedWidget->setObjectName(QString::fromUtf8("stackedWidget"));
        pageStudentInfo = new QWidget();
        pageStudentInfo->setObjectName(QString::fromUtf8("pageStudentInfo"));
        pushButton_5 = new QPushButton(pageStudentInfo);
        pushButton_5->setObjectName(QString::fromUtf8("pushButton_5"));
        pushButton_5->setGeometry(QRect(240, 250, 80, 23));
        stackedWidget->addWidget(pageStudentInfo);
        pageSchedule = new QWidget();
        pageSchedule->setObjectName(QString::fromUtf8("pageSchedule"));
        pushButton_4 = new QPushButton(pageSchedule);
        pushButton_4->setObjectName(QString::fromUtf8("pushButton_4"));
        pushButton_4->setGeometry(QRect(370, 280, 80, 23));
        stackedWidget->addWidget(pageSchedule);
        pageFinance = new QWidget();
        pageFinance->setObjectName(QString::fromUtf8("pageFinance"));
        pushButton_3 = new QPushButton(pageFinance);
        pushButton_3->setObjectName(QString::fromUtf8("pushButton_3"));
        pushButton_3->setGeometry(QRect(330, 300, 80, 23));
        stackedWidget->addWidget(pageFinance);
        pageHonor = new QWidget();
        pageHonor->setObjectName(QString::fromUtf8("pageHonor"));
        pushButton_2 = new QPushButton(pageHonor);
        pushButton_2->setObjectName(QString::fromUtf8("pushButton_2"));
        pushButton_2->setGeometry(QRect(340, 300, 80, 23));
        stackedWidget->addWidget(pageHonor);
        pageSystemSetting = new QWidget();
        pageSystemSetting->setObjectName(QString::fromUtf8("pageSystemSetting"));
        pushButton = new QPushButton(pageSystemSetting);
        pushButton->setObjectName(QString::fromUtf8("pushButton"));
        pushButton->setGeometry(QRect(370, 270, 80, 23));
        stackedWidget->addWidget(pageSystemSetting);

        horizontalLayout->addWidget(stackedWidget);

        MainWindow->setCentralWidget(centralwidget);

        retranslateUi(MainWindow);

        stackedWidget->setCurrentIndex(0);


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
        pushButton_5->setText(QCoreApplication::translate("MainWindow", "0", nullptr));
        pushButton_4->setText(QCoreApplication::translate("MainWindow", "1", nullptr));
        pushButton_3->setText(QCoreApplication::translate("MainWindow", "2", nullptr));
        pushButton_2->setText(QCoreApplication::translate("MainWindow", "3", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "4", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
