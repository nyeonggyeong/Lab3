#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <QWidget>
#include <QPushButton>
#include <QLabel>

class Calculator : public QWidget
{
    Q_OBJECT

public:
    Calculator(QWidget *parent = nullptr);

private slots:
    void numberClicked();
    void operatorClicked();
    void calculate();
    void clearScreen();

private:
    QLabel *display;

    QString pendingOperator;
    double storedValue = 0;
    bool waitingForOperand = true;

    void appendNumber(const QString &num);
};

#endif

