#include "ScheduleWidget.h"
#include "ui_ScheduleWidget.h"
#include<QDate>
#include<QPushButton>
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QLabel>
#include<QComboBox>
#include<QTableWidget>
#include<QHeaderView>
#include<QSqlQuery>
#include<QMessageBox>
#include<QFormLayout>
#include<QTimeEdit>
#include<QDialogButtonBox>
#include<QSqlError>
ScheduleWidget::ScheduleWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::ScheduleWidget)
{
    ui->setupUi(this);
    setUpUI();
    int currentYear = QDate::currentDate().year();
    QDate currentWeek = customWeekNumber(QDate::currentDate());

    loadSchedule();
}
void ScheduleWidget::loadSchedule()
{
    tableWidget->blockSignals(true); //jitemChanged
    tableWidget->clearContents();
    int year = yearComboBox->currentData().toInt();
    int week = weekComboBox->currentData().toInt();
    QPair<QDate, QDate> weekRange = getWeekRange(year, week);
    QDate startDate = weekRange.first;
    QDate endDate = weekRange.second;
    dateRangeLabel->setText(startDate.toString("yyyy-MM-dd") + "到" + endDate.toString("yyyy-MM-dd"));
    QVector<QVector<QString>> courses(7, QVector<QString>(times.count(), ""));
    QSqlQuery query;
    query.prepare("SELECT date, time, course_name FROM schedule WHERE date BETWEEN ? AND ?");
    query.addBindValue(startDate.toString("yyyy-MM-dd"));
    query.addBindValue(endDate.toString("yyyy-MM-dd"));

    if(query.exec())
    {
        while (query.next())
        {
            QDate date = QDate::fromString(query.value(0).toString(), "yyyy-MM-dd");
            QString time = query.value(1).toString();
            int dayIndex = startDate.daysTo(date);
            int timeIndex = times.indexOf(time);
            if (dayIndex >= 0 && dayIndex < 7 && timeIndex != -1)
            {
                courses[dayIndex][timeIndex] = query.value(2).toString();
            }
        }
    }

    for(int day = 0; day < 7; day++)
    {
        for(int time = 0; time < times.count(); ++time)
        {
            QTableWidgetItem* item = new QTableWidgetItem(courses[day][time]);
            item->setTextAlignment(Qt::AlignCenter);
            tableWidget->setItem(day, time, item);
        }
    }
    tableWidget->blockSignals(false);
}

QDate ScheduleWidget::customWeekNumber(const QDate &date)
{
    return QDate();
}

void ScheduleWidget::setUpUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QHBoxLayout* dateLayout = new QHBoxLayout();
    yearComboBox = new QComboBox(this);
    weekComboBox = new QComboBox(this);
    int currentYear = QDate::currentDate().year();

    for(int year = 2020; year <= currentYear + 5; year++)
    {
        yearComboBox->addItem(QString::number(year), year);
    }
    for(int week = 1; week <= 52; week++)
    {
        weekComboBox->addItem(QString("第 %1 周").arg(week), week);
    }

    dateRangeLabel = new QLabel(this);
    QPushButton* prevWeekBtn = new QPushButton("上一周", this);
    QPushButton* nextWeekBtn= new QPushButton("下一周", this);
    prevWeekBtn->setFixedWidth(200);
    nextWeekBtn->setFixedWidth(200);
    dateLayout->addWidget(new QLabel("年份：", this));
    dateLayout->addWidget(yearComboBox);
    dateLayout->addWidget(new QLabel("周数：", this));
    dateLayout->addWidget(weekComboBox);
    dateLayout->addWidget(dateRangeLabel);
    dateLayout->addStretch();

    tableWidget = new QTableWidget(this);
    // tableWidget->setAlternatingRowColors(true);
    tableWidget->setSelectionMode(QAbstractItemView::SingleSelection);
    setUpTable();

    addButton = new QPushButton("添加课程", this);
    deleteButton = new QPushButton("删除课程", this);
    addButton->setFixedWidth(200);
    deleteButton->setFixedWidth(200);

    // connect(yearComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
    //         this, &ScheduleWidget::loadSchedule);
    // connect(weekComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),
    //         this, &ScheduleWidget::loadSchedule);
    connect(addButton, &QPushButton::clicked, this, &ScheduleWidget::addCourse);
    // connect(deleteButton,&QPushButton::clicked, this, &ScheduleWidget::deleteCourse);
    // connect(prevWeekBtn,&QPushButton::clicked, this, &ScheduleWidget::showPreviousWeek);
    // connect(nextWeekBtn,&QPushButton::clicked, this, &ScheduleWidget::showNextWeek);
    // connect(tableWidget,&QTablewidget::itemChanged, this, &ScheduleWidget::handleItemChanged);

    QHBoxLayout* buttonLayout = new QHBoxLayout();
    buttonLayout->addStretch();
    buttonLayout->addWidget(prevWeekBtn);
    buttonLayout->addWidget(nextWeekBtn);
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(deleteButton);
    buttonLayout->addStretch();
    mainLayout->addLayout(dateLayout);
    mainLayout->addWidget(tableWidget);
    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);
}

void ScheduleWidget::setUpTable()
{
    QStringList days = {"星期一", "星期二", "星期三", "星期四", "星期五", "星期六", "星期日"};
    times = {"上午1", "上午2", "下午1", "下午2", "晚上1", "晚上2"};
    tableWidget->setRowCount(days.count());
    tableWidget->setColumnCount(times.count());
    int year = yearComboBox->currentData().toInt();
    int week = weekComboBox->currentData().toInt();
    QPair<QDate, QDate> weekRange = getWeekRange(year, week);

    QDate startDate = weekRange.first;
    QStringList verticalHeaders;
    for(int i = 0; i < days.count(); i++)
    {
        QDate currentDate = startDate.addDays(i);
        verticalHeaders.append(QString("%1\n%2").arg(days[i]).arg(currentDate.toString("MM/dd")));
    }
    tableWidget->setVerticalHeaderLabels(verticalHeaders);
    tableWidget->setHorizontalHeaderLabels(times);
    tableWidget->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableWidget->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableWidget->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);

}

void ScheduleWidget::addCourse()
{
    int dayIndex = tableWidget->currentRow();
    int timeIndex = tableWidget->currentColumn();
    if(dayIndex==-1 || timeIndex==-1)
    {
        QMessageBox::warning(this,"错误", "请先选择一个时间段！");
        return;
    }
    if(!tableWidget->item(dayIndex, timeIndex)->text().isEmpty())
    {
        QMessageBox::warning(this,"错误","该时间段已经被占用！");
        return;
    }
    QDialog dialog(this);
    dialog. setWindowTitle("添加课程");
    QFormLayout layout(&dialog);
    QComboBox nameCombo;
    QSqlQuery nameQuery("SELECT name FROM studentInfo");
    while(nameQuery.next()) nameCombo.addItem(nameQuery.value(0).toString());

    QMap<int, QTime> timePresets = {
        {0, QTime(9, 0)},{1, QTime(11, 0)},{2, QTime(14, 0)},
        {3, QTime(16, 0)},{4, QTime(19, 0)},{5, QTime(21, 0)}
    };

    QTimeEdit timeEdit;
    timeEdit.setDisplayFormat("HH:mm");
    timeEdit.setTime(timePresets.value(timeIndex));
    layout.addRow("学生姓名:", &nameCombo);
    layout.addRow("课程时间:", &timeEdit);
    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel);
    buttons.button(QDialogButtonBox::Ok)->setText("确定");
    buttons.button(QDialogButtonBox::Cancel)->setText("取消");
    layout.addRow(&buttons);
    connect(&buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if(dialog.exec() != QDialog::Accepted) return;

    QString courseName = QString("%1%2").arg(nameCombo.currentText()).arg(timeEdit.time().toString("HH:mm"));

    int year = yearComboBox->currentData().toInt();
    int week = weekComboBox->currentData().toInt();
    QPair<QDate, QDate> weekRange = getWeekRange(year, week);

    QDate currentDate = weekRange.first.addDays(dayIndex);
    QString timeSlot = times[timeIndex];

    QSqlQuery query;
    query.prepare("INSERT INTO schedule (date, time, course_name) VALUES(?, ?, ?)");
    query.addBindValue(currentDate.toString("yyyy-MM-dd"));
    query.addBindValue(timeSlot);
    query.addBindValue(courseName);
    if(!query.exec())
    {
        qDebug() << "SQL Error:" << query.lastError().text();
        qDebug() << "Executed SQL:" << query.executedQuery();
        qDebug() << "Bound Values:" << currentDate << timeSlot << courseName;
        QMessageBox::critical(this, "错误", "添加失败：" + query.lastError().text());
    }
    else
    {
        loadSchedule();
    }
}

QPair<QDate, QDate> ScheduleWidget::getWeekRange(int year, int week)
{
    QDate startDate(year,1, 1);
    int daysToSubtract = startDate.dayOfWeek()- Qt::Monday;
    if(daysToSubtract>0)
    {
        startDate=startDate.addDays(-daysToSubtract);
    }
    QDate weekStart = startDate.addDays((week-1)*7);
    QDate weekEnd=weekStart.addDays(6);
    return qMakePair(weekStart, weekEnd);
}
ScheduleWidget::~ScheduleWidget()
{
    delete ui;
}
