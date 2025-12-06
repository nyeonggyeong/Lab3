#include "calculator.h"
#include <QGridLayout>

Calculator::Calculator(QWidget *parent)
    : QWidget(parent)
{
    display = new QLabel("0");
    display->setAlignment(Qt::AlignRight);
    display->setMinimumHeight(40);
    display->setStyleSheet("font-size: 20px; padding: 5px; border: 1px solid gray;");

    QGridLayout *layout = new QGridLayout(this);

    layout->addWidget(display, 0, 0, 1, 4);

    QString numbers[10] = {"0","1","2","3","4","5","6","7","8","9"};

    int pos = 0;

    // 숫자 버튼 생성 (1~9)
    for (int i = 1; i <= 9; i++) {
        QPushButton *btn = new QPushButton(numbers[i]);
        connect(btn, &QPushButton::clicked, this, &Calculator::numberClicked);
        layout->addWidget(btn, (pos / 3) + 1, pos % 3);
        pos++;
    }

    // 0 버튼
    QPushButton *zeroBtn = new QPushButton("0");
    connect(zeroBtn, &QPushButton::clicked, this, &Calculator::numberClicked);
    layout->addWidget(zeroBtn, 4, 0);

    // Clear 버튼
    QPushButton *clearBtn = new QPushButton("C");
    connect(clearBtn, &QPushButton::clicked, this, &Calculator::clearScreen);
    layout->addWidget(clearBtn, 4, 1);

    // 연산자 버튼들
    QString ops[4] = {"+", "-", "×", "÷"};
    for (int i = 0; i < 4; i++) {
        QPushButton *btn = new QPushButton(ops[i]);
        connect(btn, &QPushButton::clicked, this, &Calculator::operatorClicked);
        layout->addWidget(btn, i + 1, 3);
    }

    // = 버튼
    QPushButton *eqBtn = new QPushButton("=");
    connect(eqBtn, &QPushButton::clicked, this, &Calculator::calculate);
    layout->addWidget(eqBtn, 4, 2);
}

void Calculator::appendNumber(const QString &num)
{
    if (waitingForOperand) {
        display->setText(num);
        waitingForOperand = false;
    } else {
        display->setText(display->text() + num);
    }
}

void Calculator::numberClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    appendNumber(btn->text());
}

void Calculator::operatorClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    double value = display->text().toDouble();

    if (!pendingOperator.isEmpty())
        calculate();

    storedValue = value;
    pendingOperator = btn->text();
    waitingForOperand = true;
}

void Calculator::calculate()
{
    double operand = display->text().toDouble();
    double result = storedValue;

    if (pendingOperator == "+") result += operand;
    else if (pendingOperator == "-") result -= operand;
    else if (pendingOperator == "×") result *= operand;
    else if (pendingOperator == "÷") {
        if (operand != 0)
            result /= operand;
        else
            display->setText("Error"), pendingOperator.clear();
        return;
    }

    display->setText(QString::number(result));
    pendingOperator.clear();
    storedValue = result;
    waitingForOperand = true;
}

void Calculator::clearScreen()
{
    display->setText("0");
    storedValue = 0;
    pendingOperator = "";
    waitingForOperand = true;
}

