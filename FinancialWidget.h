#ifndef FINANCIALWIDGET_H
#define FINANCIALWIDGET_H

#include <QWidget>
#include<QChartView>
#include<QTableWidget>
#include<QComboBox>
#include<QPushButton>
#include<QDateEdit>

namespace Ui {
class FinancialWidget;
}

class FinancialWidget : public QWidget
{
    Q_OBJECT

public:
    explicit FinancialWidget(QWidget *parent = nullptr);
    ~FinancialWidget();
    void loadFinancialRecords();
    void updatePieChart();
    void updateChart();
    void populateStudentComboBox();
    void addRecord();
    void editRecord();
    void deleteRecord();
private:
    Ui::FinancialWidget *ui;
    void setupUI();
    QChartView* pieChartView;
    QTableWidget* tableWidget;
    QComboBox* studentComboBox;
    QPushButton* addButton;
    QPushButton* deleteButton;
    QPushButton* editButton;
    QChartView* chartview;
    QDateEdit* startDateEdit;
    QDateEdit* endDateEdit;

};

#endif // FINANCIALWIDGET_H
