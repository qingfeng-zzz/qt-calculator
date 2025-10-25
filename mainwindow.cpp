#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QDebug>
#include <math.h>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    digitBTNs = {{Qt::Key_0, ui->btnNum0},
                 {Qt::Key_1, ui->btnNum1},
                 {Qt::Key_2, ui->btnNum2},
                 {Qt::Key_3, ui->btnNum3},
                 {Qt::Key_4, ui->btnNum4},
                 {Qt::Key_5, ui->btnNum5},
                 {Qt::Key_6, ui->btnNum6},
                 {Qt::Key_7, ui->btnNum7},
                 {Qt::Key_8, ui->btnNum8},
                 {Qt::Key_9, ui->btnNum9},
                 };
    foreach(auto btn,digitBTNs)
        connect(btn,SIGNAL(clicked()), this, SLOT(btnNumClicked()));
    // connect(ui->btnNum0, SIGNAL(clicked()), this, SLOT(btnNumClicked()));
    // connect(ui->btnNum1, SIGNAL(clicked()), this, SLOT(btnNumClicked()));
    // connect(ui->btnNum2, SIGNAL(clicked()), this, SLOT(btnNumClicked()));
    // connect(ui->btnNum3, SIGNAL(clicked()), this, SLOT(btnNumClicked()));
    // connect(ui->btnNum4, SIGNAL(clicked()), this, SLOT(btnNumClicked()));
    // connect(ui->btnNum5, SIGNAL(clicked()), this, SLOT(btnNumClicked()));
    // connect(ui->btnNum6, SIGNAL(clicked()), this, SLOT(btnNumClicked()));
    // connect(ui->btnNum7, SIGNAL(clicked()), this, SLOT(btnNumClicked()));
    // connect(ui->btnNum8, SIGNAL(clicked()), this, SLOT(btnNumClicked()));
    // connect(ui->btnNum9, SIGNAL(clicked()), this, SLOT(btnNumClicked()));

    connect(ui->btnMultiple,SIGNAL(clicked()), this, SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnPlus,SIGNAL(clicked()), this, SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnMinus,SIGNAL(clicked()), this, SLOT(btnBinaryOperatorClicked()));
    connect(ui->btnDivide,SIGNAL(clicked()), this, SLOT(btnBinaryOperatorClicked()));


    connect(ui->btnPercentage,SIGNAL(clicked()), this, SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnInverse,SIGNAL(clicked()), this, SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSquare,SIGNAL(clicked()), this, SLOT(btnUnaryOperatorClicked()));
    connect(ui->btnSqrt,SIGNAL(clicked()), this, SLOT(btnUnaryOperatorClicked()));

}

MainWindow::~MainWindow()
{
    delete ui;
}
QString MainWindow::calculation(bool *ok)
{
    double result = 0;
    bool success = true;

    // 循环处理所有运算符和操作数（支持多步运算）
    while (operands.size() >= 2 && !opcodes.isEmpty()) {
        double operand1 = operands.front().toDouble();
        operands.pop_front();
        double operand2 = operands.front().toDouble();
        operands.pop_front();

        QString op = opcodes.front();
        opcodes.pop_front();

        // 修正运算符判断（根据实际按钮文本调整，这里假设乘法按钮是"×"，减法是"-"）
        if (op == "+") {
            result = operand1 + operand2;
        } else if (op == "-") { // 修复减法判断（原错误为"2"）
            result = operand1 - operand2;
        } else if (op == "×" || op == "*") { // 同时支持"×"和"*"（根据实际按钮文本选择）
            result = operand1 * operand2;
        } else if (op == "/") {
            if (operand2 == 0) { // 新增除零保护
                success = false;
                ui->statusbar->showMessage("错误：除数不能为0");
                if (ok) *ok = success;
                return "Error";
            }
            result = operand1 / operand2;
        } else {
            success = false;
            ui->statusbar->showMessage("未知运算符：" + op);
            if (ok) *ok = success;
            return "Error";
        }

        operands.push_front(QString::number(result)); // 结果作为新操作数继续计算
        ui->statusbar->showMessage(QString("计算：%1 %2 %3 = %4").arg(operand1).arg(op).arg(operand2).arg(result));
    }

    // 若剩余1个操作数，直接作为结果
    if (operands.size() == 1) {
        result = operands.front().toDouble();
    } else if (operands.isEmpty() && opcodes.isEmpty()) {
        result = 0; // 无输入时返回0
    } else {
        success = false;
        ui->statusbar->showMessage("错误：操作数不足");
    }

    if (ok) *ok = success;
    return QString::number(result);
}



void MainWindow::btnNumClicked()
{
    QString digit = qobject_cast<QPushButton *>(sender())->text();
    if (digit == "0" && operand == "0")
        digit = "";
    if(operand == "0" && digit != "0")
        operand = "";
    operand += digit;
    ui->display->setText(operand);
}

void MainWindow::btnUnaryOperatorClicked()
{
    if (operand != "") {
        double result = operand.toDouble();
        operand = "";

        QString op = qobject_cast<QPushButton *>(sender())->text();

        if (op == "%")
            result /= 100.0;
        else if (op == "1/x")
            result = 1 / result;
        else if (op == "x^2")
            result *= result;
        else if (op == "√")
            result = sqrt(result);
        else if(op == "+/-") // 新增+/-取反逻辑
            result = -result;  // 取相反符号


        operands.push_back(QString::number(result));

        ui->display->setText(QString::number(result));
    }
}

void MainWindow::on_btnPeriod_clicked()
{
    if (!operand.contains("."))
        operand += qobject_cast<QPushButton *>(sender())->text();
    ui->display->setText(operand);
}

void MainWindow::on_btnDel_clicked()
{
    operand = operand.left(operand.length() - 1);
    ui->display->setText(operand);
}


void MainWindow::on_btnClear_clicked()
{
    operand.clear();
    ui->display->setText(operand);
}



void MainWindow::btnBinaryOperatorClicked()
{
    ui->statusbar->showMessage("last operand " + operand);
    QString opcode = qobject_cast<QPushButton *>(sender())->text();

    if (operand != "") {
        operands.push_back(operand);
        operand = "";

        opcodes.push_back(opcode);
    }

    QString result = calculation();
    ui->display->setText(result);
}

void MainWindow::on_btnEqual_clicked()
{
    if (operand != "") {
        operands.push_back(operand);
        operand = "";
    }

    QString result = calculation();
    ui->display->setText(result);
}

void MainWindow::keyPressEvent(QKeyEvent *event)
{
    foreach(auto btnKey, digitBTNs.keys()){
        if(event->key() == btnKey)
            digitBTNs[btnKey]->animateClick();
    }

    switch(event->key()){
    case Qt::Key_Plus: ui->btnPlus->animateClick(); break;
    case Qt::Key_Minus: ui->btnMinus->animateClick(); break;
    case Qt::Key_Asterisk: ui->btnMultiple->animateClick(); break;
    case Qt::Key_Slash: ui->btnDivide->animateClick(); break;
    case Qt::Key_Enter:
    case Qt::Key_Return: ui->btnEqual->animateClick(); break;
    case Qt::Key_Backspace: ui->btnDel->animateClick(); break;
    case Qt::Key_Period:
    case Qt::Key_Comma:
        ui->btnPeriod->animateClick();
        break;
    }
}

