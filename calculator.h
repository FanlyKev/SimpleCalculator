#ifndef CALCULATOR_H
#define CALCULATOR_H

#include <QWidget>
#include <QLineEdit>
#include <QPushButton>
#include <QGridLayout>

class Calculator : public QWidget
{
    Q_OBJECT

public:
    explicit Calculator(QWidget *parent = nullptr);
    ~Calculator() override;

private slots:
    void onButtonClicked();

private:
    QLineEdit *display;

    double firstOperand = 0.0;
    QString pendingOperator = "";
    bool waitingForOperand = true;

    void calculate(double rightOperand, const QString &op);
};

#endif // CALCULATOR_H
