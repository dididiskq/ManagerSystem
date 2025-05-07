#include "StudentInfoWidget.h"
#include "ui_StudentInfoWidget.h"
#include<QSqlQuery>
#include<QDialog>
#include<QGroupBox>
#include<QFormLayout>
#include<QLineEdit>
#include<QComboBox>
#include<QDateEdit>
#include<QLabel>
#include<QFileDialog>
#include<QStandardPaths>
#include<QBuffer>
#include<QMessageBox>
#include<QSqlError>
#include"TableDelegates.h"
#include"DateEditDelegate.h"
#include"ImageDelegate.h"
StudentInfoWidget::StudentInfoWidget(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::StudentInfoWidget)
{
    ui->setupUi(this);
    ui->tableWidget->verticalHeader()->setDefaultSectionSize(100);
    // ui->tableWidget->setAlternatingRowColors(true);

    ComboBoxDelegate* genderDelegate = new ComboBoxDelegate(this);
    genderDelegate->setItems(QStringList()<<"男"<<"女");
    ui->tableWidget->setItemDelegateForColumn(2, genderDelegate);

    ComboBoxDelegate* processDelegate = new ComboBoxDelegate(this);
    processDelegate->setItems(QStringList()<<"0%"<<"20%"<<"40%"<<"60%"<<"80%"<<"100%");
    ui->tableWidget->setItemDelegateForColumn(6, processDelegate);

    ui->tableWidget->setItemDelegateForColumn(3, new DateEditDelegate(this));
    ui->tableWidget->setItemDelegateForColumn(4, new DateEditDelegate(this));
    ui->tableWidget->setItemDelegateForColumn(7, new ImageDelegate(this));

    connect(ui->tableWidget, &QTableWidget::itemChanged, this, &StudentInfoWidget::handleItemChanged);
    refreshTable();
}

StudentInfoWidget::~StudentInfoWidget()
{
    delete ui;
}

void StudentInfoWidget::refreshTable()
{
    ui->tableWidget->blockSignals(true);
    ui->tableWidget->setRowCount(0);
    QSqlQuery query("SELECT * FROM studentInfo");
    while (query.next())
    {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);

        for(int col = 0; col < ui->tableWidget->columnCount(); ++col)
        {
            QTableWidgetItem* item = new QTableWidgetItem();
            item->setTextAlignment(Qt::AlignCenter);

            if(col == ui->tableWidget->columnCount() -1 ) //处理照片列
            {
                QByteArray photoData = query.value(col).toByteArray();
                if(!photoData.isEmpty())
                {
                    QPixmap photo;
                    photo.loadFromData(photoData);
                    item->setData(Qt::DecorationRole, photo.scaled(100, 100, Qt::KeepAspectRatio));
                    item->setData(Qt::UserRole, photoData);
                }
            }
            else
            {
                item->setText(query.value(col).toString());
            }
            ui->tableWidget->setItem(row, col, item);
        }
    }
    ui->tableWidget->blockSignals(false);
}

QGroupBox *StudentInfoWidget::createFormGroup()
{
    QGroupBox* fromGroup = new QGroupBox("基本信息");
    QFormLayout* formLayout = new QFormLayout(fromGroup);
    QLineEdit* idEdit=new QLineEdit();
    idEdit->setObjectName("idEdit");
    QLineEdit* nameEdit=new QLineEdit();
    nameEdit->setObjectName("nameEdit");
    QComboBox* genderCombo=new QComboBox();
    genderCombo->setObjectName("genderCombo");
    QDateEdit* birthdayEdit = new QDateEdit(QDate::currentDate()); birthdayEdit->setObjectName("birthdayEdit");
    QDateEdit* joinDateEdit = new QDateEdit(QDate::currentDate()); joinDateEdit->setObjectName("joinDateEdit");
    QLineEdit* goalEdit = new QLineEdit(); goalEdit->setObjectName("goalEdit");
    QComboBox* progressCombo = new QComboBox();
    progressCombo->setObjectName("progressCombo");
    //配置控件
    genderCombo->addItems({"男", "女"});
    progressCombo->addItems({"0%", "20%", "40%", "60%", "80%", "100%" });
    birthdayEdit->setDisplayFormat("yyyy-MM-dd");
    joinDateEdit->setDisplayFormat("yyyy-MM-dd");
    birthdayEdit->setCalendarPopup(true);
    joinDateEdit->setCalendarPopup(true);
    //添加控件到表单
    formLayout->addRow("编号：", idEdit);
    formLayout->addRow("姓名：", nameEdit);
    formLayout->addRow("性别：", genderCombo);
    formLayout->addRow("出生日期：", birthdayEdit);
    formLayout->addRow("入学日期：", joinDateEdit);
    formLayout->addRow("学习目标：", goalEdit);
    formLayout->addRow("当前进度：", progressCombo);
    return fromGroup;
}

QGroupBox *StudentInfoWidget::createPhotoGroup()
{
    QGroupBox* photoGroup = new QGroupBox("照片上传");
    QVBoxLayout* photoLayout = new QVBoxLayout(photoGroup);

    //初始化控件
    QLabel* lblPhotoPreview = new QLabel();
    QPushButton* btnSelectPhoto = new QPushButton("选择照片");
    //配置控件
    lblPhotoPreview->setAlignment(Qt::AlignCenter);
    lblPhotoPreview->setMinimumSize(200, 200);
    btnSelectPhoto->setFixedSize(100, 40);
    //添加控件到布局
    photoLayout->addWidget(lblPhotoPreview);
    photoLayout->addWidget(btnSelectPhoto, 0, Qt::AlignCenter);
    //连接照片选择功能
    // 连接照片选择功能
    connect(btnSelectPhoto, &QPushButton::clicked, [this, lblPhotoPreview]() {
        // 声明存储照片数据的成员变量（需在类头文件中定义）

        QString fileName = QFileDialog::getOpenFileName(
            this,
            tr("选择学生照片"),
            QStandardPaths::writableLocation(QStandardPaths::PicturesLocation),
            tr("图片文件 (*.png *.jpg *.jpeg)")
            );

        if (!fileName.isEmpty())
        {
            QPixmap pixmap(fileName);
            if (!pixmap.isNull())
            {
                // 智能缩放保持宽高比
                pixmap = pixmap.scaled(
                    lblPhotoPreview->width() - 30,
                    lblPhotoPreview->height() - 30,
                    Qt::KeepAspectRatio,
                    Qt::SmoothTransformation
                    );

                // 显示预览图
                lblPhotoPreview->setPixmap(pixmap);

                // 转换为PNG格式字节数组
                QBuffer buffer(&photoData);
                buffer.open(QIODevice::WriteOnly);
                if(pixmap.save(&buffer, "PNG"))
                {
                    qDebug() << "图片转换成功，大小：" << photoData.size() << "字节";
                }
                else
                {
                    QMessageBox::warning(this, tr("错误"), tr("图片格式转换失败！"));
                }
            }
            else
            {
                QMessageBox::warning(this, tr("错误"), tr("无法加载图片文件！"));
            }
        }
    });
    return photoGroup;
}

void StudentInfoWidget::handleDialogAccepted(QGroupBox* form, QGroupBox* photo)
{
    // 获取表单控件
    QLineEdit* idEdit = form->findChild<QLineEdit*>("idEdit");
    QLineEdit* nameEdit = form->findChild<QLineEdit*>("nameEdit");
    QComboBox* genderCombo = form->findChild<QComboBox*>("genderCombo");
    QDateEdit* birthdayEdit = form->findChild<QDateEdit*>("birthdayEdit");
    QDateEdit* joinDateEdit = form->findChild<QDateEdit*>("joinDateEdit");
    QLineEdit* goalEdit = form->findChild<QLineEdit*>("goalEdit");
    QComboBox* progressCombo = form->findChild<QComboBox*>("progressCombo");

    // 基础校验
    if (idEdit->text().isEmpty() || nameEdit->text().isEmpty())
    {
        QMessageBox::warning(this, tr("错误"), tr("学号和姓名不能为空！"));
        return;
    }

    // 学号唯一性校验
    QSqlQuery checkQuery;
    checkQuery.prepare("SELECT id FROM studentInfo WHERE id = ?");
    checkQuery.addBindValue(idEdit->text());

    if (checkQuery.exec() && checkQuery.next()) {
        QMessageBox::warning(this,
                             tr("错误"),
                             tr("学号 %1 已存在！").arg(idEdit->text()));
        return;
    }

    // 开启事务
    QSqlDatabase::database().transaction();
    QSqlQuery insertQuery;
    insertQuery.prepare("INSERT INTO studentInfo "
                        "(id, name, gender, birthday, join_date, study_goal, progress, photo) "
                        "VALUES (?, ?, ?, ?, ?, ?, ?, ?)");

    // 绑定基本数据参数（后续需添加照片参数）
    insertQuery.addBindValue(idEdit->text());
    insertQuery.addBindValue(nameEdit->text());
    insertQuery.addBindValue(genderCombo->currentText());
    insertQuery.addBindValue(birthdayEdit->date().toString("yyyy-MM-dd"));
    insertQuery.addBindValue(joinDateEdit->date().toString("yyyy-MM-dd"));
    insertQuery.addBindValue(goalEdit->text());
    insertQuery.addBindValue(progressCombo->currentIndex());
    insertQuery.addBindValue(photoData.isEmpty() ? QVariant(): photoData);

    if (!insertQuery.exec())
    {  // 修正 execo → exec
        QSqlDatabase::database().rollback();  // 修正 rollbackO → rollback
        qDebug() << insertQuery.lastQuery();  // 查看实际执行的SQL语句
        QMessageBox::critical(this,
                              tr("错误"),
                              tr("添加失败：") + insertQuery.lastError().text());
    }
    else
    {
        QSqlDatabase::database().commit();
        // 修正 freshTable → 触发信号更新界面
        refreshTable();
        // 修正中文符号和拼写错误
        QMessageBox::information(this,
                                 tr("成功"),
                                 tr("已成功添加学生：%1").arg(nameEdit->text()));
    }
}

void StudentInfoWidget::on_btnAdd_clicked()
{
    QDialog dlg(this);
    dlg.setWindowTitle(tr("添加学生信息"));
    dlg.setMinimumSize(600, 400);

    //初始化对话框布局
    QVBoxLayout* mainLayout = new QVBoxLayout(&dlg);
    QHBoxLayout* contentLayout = new QHBoxLayout();
    mainLayout->addLayout(contentLayout);
    //添加表单和照片区域
    QGroupBox* formGroup = createFormGroup();
    QGroupBox* photoGroup = createPhotoGroup();
    contentLayout->addWidget(formGroup, 1);
    contentLayout->addWidget(photoGroup, 1);
    //添加按钮区域
    QHBoxLayout* btnLayout = new QHBoxLayout();
    QPushButton* btnConfirm = new QPushButton("确定");
    QPushButton* btnCancel = new QPushButton("取消");
    btnConfirm->setFixedWidth(150);
    btnCancel->setFixedWidth(150);

    btnLayout->addWidget(btnConfirm);
    btnLayout->addWidget(btnCancel);
    mainLayout->addLayout(btnLayout);

    //连接按钮信号
    connect(btnConfirm, &QPushButton::clicked, &dlg, &QDialog::accept);
    connect(btnCancel, &QPushButton::clicked, &dlg, &QDialog::reject);

    //执行对话框
    if(dlg.exec() == QDialog::Accepted)
    {
        handleDialogAccepted(formGroup, photoGroup);
    }

}


void StudentInfoWidget::on_btnDeleteLine_clicked()
{
    auto selected = ui->tableWidget->selectionModel()->selectedRows();
    if(selected.isEmpty())
    {
        QMessageBox::warning(this, "警告", "请先选择要删除的行!");
        return;
    }

    QSqlDatabase::database().transaction();
    foreach (const QModelIndex& index, selected)
    {
        QString id = ui->tableWidget->item(index.row(), 0)->text();
        QSqlQuery query;
        query.prepare("DELETE FROM studentInfo WHERE id = ?");
        query.addBindValue(id);
        if(!query.exec())
        {
            QSqlDatabase::database().rollback();
            QMessageBox::warning(this, "错误", "删除失败：" + query.lastError().text());
            return;
        }
    }
    QSqlDatabase::database().commit();
    refreshTable();
}

void StudentInfoWidget::on_btnDeleteItem_clicked()
{
    // 获取选中的表格项
    auto selected = ui->tableWidget->selectedItems();
    if (selected.isEmpty())
    {
        QMessageBox::warning(this,
                             tr("警告"),
                             tr("请先选择要删除的单元格！"));
        return;
    }

    // 开启事务
    QSqlDatabase::database().transaction();

    // 遍历所有选中项
    foreach (QTableWidgetItem* item, selected)
    {
        int row = item->row();
        int col = item->column();

        // 获取当前行的学号（假设学号在第0列）
        QString id = ui->tableWidget->item(row, 0)->text();

        // 定义可删除的字段列表（根据图片中的字段名）
        const QStringList columns = {
            "id", "name", "gender", "birthday",
            "join_date", "study_goal", "progress", "photo"
        };



        // 准备SQL语句（实际应为DELETE逻辑，图片中的UPDATE疑似逻辑错误）
        QSqlQuery query;
        query.prepare(QString("UPDATE studentInfo SET %1 = ? WHERE id = ?").arg(columns[col]));

        query.addBindValue("");
        query.addBindValue(id);

        // 执行删除操作
        if (!query.exec())
        {
            QSqlDatabase::database().rollback();
            QMessageBox::critical(this,
                                  tr("错误"),
                                  tr("删除失败：") + query.lastError().text());
            return;
        }
    }

    // 提交事务
    QSqlDatabase::database().commit();

    // 刷新表格显示
    refreshTable();

    // 提示操作成功
    QMessageBox::information(this,
                             tr("成功"),
                             tr("已成功删除选中的数据！"));
}

void StudentInfoWidget::handleItemChanged(QTableWidgetItem *item)
{
    // 获取当前修改项信息
    const int row = item->row();
    const int col = item->column();

    // 阻止修改ID列
    if (col == 0)
    {
        QMessageBox::warning(this, "警告","学号是主键，不能修改！");
        refreshTable();
        return;
    }

    const QString originalId = ui->tableWidget->item(row,0)->text();
    const QString columnName = QStringList{"id", "name", "gender", "birthday",
                                           "join_date", "study_goal","progress","photo"}[col]; // 原图缺少引号

    // 开启事务
    QSqlDatabase::database().transaction();

    try {
        QSqlQuery updateQuery;
        // 原图占
        updateQuery.prepare(QString("UPDATE studentInfo SET %1 = ? WHERE id=?").arg(columnName));

        // 绑定数据
        if (columnName == "photo")
        {
            updateQuery.addBindValue(item->data(Qt::UserRole).toByteArray());
        }
        else
        {
            updateQuery.addBindValue(item->text().trimmed());
        }
        updateQuery.addBindValue(originalId); // 原图拼写majorfinalid

        // 执行更新
        if (!updateQuery.exec())
        {
            throw std::runtime_error("更新失败：" +
                                     updateQuery.lastError().text().toStdString());
        }

        // 提交事务
        QSqlDatabase::database().commit();
    }
    catch (const std::exception& e)
    {
        // 回滚事务
        QSqlDatabase::database().rollback();
        // 恢复显示
        refreshTable();
        // 显示错误
        QMessageBox::critical(this, "操作失败",
                              QString::fromLocal8Bit(e.what()));
    }
}
