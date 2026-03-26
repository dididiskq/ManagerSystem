#include "FinancialWidget.h"
#include "ui_FinancialWidget.h"
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QLabel>
#include<QSqlQuery>
#include<QHeaderView>
#include<QLineSeries>
#include<QDialog>
#include<QFormLayout>
#include<QLineEdit>
#include<QDialogButtonBox>
#include<QMessageBox>
FinancialWidget::FinancialWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::FinancialWidget)
{
    ui->setupUi(this);
    setupUI();
    populateStudentComboBox();
}

FinancialWidget::~FinancialWidget()
{
    delete ui;
}

void FinancialWidget::loadFinancialRecords()
{
    tableWidget->setRowCount(0);

    QString studentId = studentComboBox->currentData().toString();
    QDate startDate = startDateEdit->date();
    QDate endDate = endDateEdit->date();

    QString queryStr = QString(
    "SELECT fr.id, s.name, fr.payment_date, fr.amount, fr.payment_type, fr.notes"
    "FROM financialRecords fr"
    "JOIN studentInfo s ON fr.student_id = s.id "
    "WHERE fr.payment_date BETWEEN '%1' AND '%2' %3"
    ).arg(startDate. toString("yyyy-MM-dd"),
                                endDate.toString("yyyy-MM-dd"),
                                (studentId != "-1") ? QString("AND fr.student_id = '%1'").arg(studentId): "");
    QSqlQuery query(queryStr);

    while(query.next())
    {
        int row = tableWidget->rowCount();
        tableWidget->insertRow(row);

        for (int col = 0; col < 6; ++col)
        {
            QTableWidgetItem* item = new QTableWidgetItem(query.value(col).toString());
            item->setTextAlignment(Qt::AlignCenter);
            tableWidget->setItem(row, col, item);
        }
    }
    tableWidget->horizontalHeader()->setDefaultAlignment(Qt::AlignCenter);
    updateChart(); //更新折线图
    updatePieChart(); //更新饼图
}

void FinancialWidget::updatePieChart()
{

}

void FinancialWidget::updateChart()
{
    // QSqlQuery query("SELECT payment_date, SUM(amount) FROM financialRecords GROUP BY payment_date");
    // QLineSeries* series = new QLineSeries();
    // while (query.next())
    // {
    //     QDate date = query.value(0).toDate();
    //     qreal amount = query.value(1).toDouble();
    //     series->append(date.toJulianDay(), amount);
    // }

    // QChart* chart = new QChart();
    // chart->addSeries(series);
    // chart->createDefaultAxes();
    // chart->setTitle("Financial Records Over Time");
    // chartview->setChart(chart);
}
void FinancialWidget::editRecord()
{

}
void FinancialWidget::deleteRecord()
{

}
void FinancialWidget::addRecord()
{
    // 创建对话框
    QDialog dialog(this);
    dialog.setWindowTitle("添加缴费记录");


    // 创建主布局
    QVBoxLayout *mainLayout = new QVBoxLayout(&dialog);

    // 创建表单布局
    QFormLayout *formLayout = new QFormLayout();

    // 学生名称（只读）
    QLabel *nameLabel = new QLabel("学生名称：");
    QLabel *nameValue = new QLabel("张三");  // 实际应用中应从数据获取
    formLayout->addRow(nameLabel, nameValue);

    // 缴费日期
    QLabel *dateLabel = new QLabel("缴费日期：");
    QDateEdit *dateEdit = new QDateEdit(QDate(2025, 2, 4)); // 设置默认日期
    dateEdit->setCalendarPopup(true);
    dateEdit->setDisplayFormat("yyyy/M/d");
    formLayout->addRow(dateLabel, dateEdit);

    // 金额输入
    QLabel *amountLabel = new QLabel("金额：");
    QLineEdit *amountEdit = new QLineEdit();
    amountEdit->setValidator(new QDoubleValidator(0, 100000, 2, amountEdit)); // 金额验证
    formLayout->addRow(amountLabel, amountEdit);

    // 支付类型
    QLabel *typeLabel = new QLabel("支付类型：");
    QComboBox *typeCombo = new QComboBox();
    typeCombo->addItems({"现金", "支付宝", "微信支付", "银行卡", "其他"});
    formLayout->addRow(typeLabel, typeCombo);

    // 备注
    QLabel *noteLabel = new QLabel("备注：");
    QLineEdit *noteEdit = new QLineEdit();
    formLayout->addRow(noteLabel, noteEdit);

    mainLayout->addLayout(formLayout);

    // 按钮区域
    QDialogButtonBox *buttonBox = new QDialogButtonBox();
    QPushButton *confirmBtn = new QPushButton("确定");
    QPushButton *cancelBtn = new QPushButton("取消");
    buttonBox->addButton(confirmBtn, QDialogButtonBox::AcceptRole);
    buttonBox->addButton(cancelBtn, QDialogButtonBox::RejectRole);

    mainLayout->addWidget(buttonBox);

    // 连接信号槽
    QObject::connect(confirmBtn, &QPushButton::clicked, [&]() {
        // 验证金额是否有效
        if (amountEdit->text().isEmpty()) {
            QMessageBox::warning(&dialog, "输入错误", "金额不能为空");
            return;
        }

        // 获取所有输入值
        QString studentName = nameValue->text();
        QDate paymentDate = dateEdit->date();
        double amount = amountEdit->text().toDouble();
        QString paymentType = typeCombo->currentText();
        QString notes = noteEdit->text();

        // 实际保存逻辑（根据需求实现）
        qDebug() << "保存记录:"
                 << "\n学生:" << studentName
                 << "\n日期:" << paymentDate.toString("yyyy/M/d")
                 << "\n金额:" << amount
                 << "\n支付方式:" << paymentType
                 << "\n备注:" << notes;

        dialog.accept();
    });

    QObject::connect(cancelBtn, &QPushButton::clicked, &dialog, &QDialog::reject);

    // 显示对话框
    if (dialog.exec() == QDialog::Accepted)
    {
        // 记录保存成功后的操作（可选）
    }
}
void FinancialWidget::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    QHBoxLayout* topLayout = new QHBoxLayout();
    QHBoxLayout* middleLayout = new QHBoxLayout();
    chartview = new QChartView();
    mainLayout->addLayout(topLayout);
    mainLayout->addLayout(middleLayout, 60);
    mainLayout->addWidget(chartview, 40);

    // 顶部筛选条件与按钮布局
    topLayout->addWidget(new QLabel("学生姓名：", this));
    studentComboBox = new QComboBox(this);
    topLayout->addWidget(studentComboBox);

    topLayout->addWidget(new QLabel("起始日期：", this));
    startDateEdit = new QDateEdit(QDate::currentDate().addMonths(-1));
    startDateEdit->setCalendarPopup(true);
    topLayout->addWidget(startDateEdit);

    topLayout->addWidget(new QLabel("结束日期：", this));
    endDateEdit = new QDateEdit(QDate::currentDate());
    endDateEdit->setCalendarPopup(true);
    topLayout->addWidget(endDateEdit);

    addButton = new QPushButton("添加");
    deleteButton = new QPushButton("删除");
    editButton = new QPushButton("修改");
    topLayout->addWidget(addButton);
    topLayout->addWidget(deleteButton);
    topLayout->addWidget(editButton);
    topLayout->addStretch();

    //主内容布局
    tableWidget = new QTableWidget();
    tableWidget->setFixedWidth(500);
    tableWidget->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableWidget->setAlternatingRowColors(true);
    QStringList header = QStringList()<<"ID"<<"学生姓名"<<"缴费日期"<<"金额"<<"支付类型"<<"备注";
    tableWidget->setColumnCount(header.count());
    tableWidget->setHorizontalHeaderLabels(header);
    tableWidget->setColumnHidden(0, true);
    middleLayout->addWidget(tableWidget);
    pieChartView = new QChartView();
    middleLayout->addWidget(pieChartView);
    chartview->setRenderHint(QPainter::Antialiasing);
    chartview->setMinimumHeight(200);//最小高度保障

    connect(addButton, &QPushButton::clicked, this, &FinancialWidget::addRecord);
    connect(deleteButton, &QPushButton::clicked, this, &FinancialWidget::deleteRecord);
    connect(editButton,&QPushButton::clicked, this, &FinancialWidget::editRecord);
    connect(studentComboBox, QOverload<int>::of(&QComboBox::currentIndexChanged),this, &FinancialWidget::loadFinancialRecords);
    connect(startDateEdit, &QDateEdit::dateChanged, this, &FinancialWidget::loadFinancialRecords);
    connect(endDateEdit, &QDateEdit::dateChanged, this, &FinancialWidget::loadFinancialRecords);
}
//填充studentComboBox下拉框，下拉框用于选择学生
void FinancialWidget::populateStudentComboBox()
{
    studentComboBox->clear();
    studentComboBox->addItem("所有学生", QVariant("-1"));
    QSqlQuery query("SELECT id, name FROM studentInfo");
    while (query.next())
    {
        QString id = query.value(0).toString();
        QString name = query.value(1).toString();
        studentComboBox->addItem(name, QVariant(id));
    }
}
