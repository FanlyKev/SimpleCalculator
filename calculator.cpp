#include "calculator.h"
#include <QVBoxLayout>

Calculator::Calculator(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("Calculator");
    setStyleSheet("background-color: #121214;");
    setFixedSize(360, 600);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(20, 24, 20, 24);
    mainLayout->setSpacing(16);

    display = new QLineEdit("0", this);
    display->setReadOnly(true);
    display->setAlignment(Qt::AlignRight);
    display->setStyleSheet(
        "QLineEdit{"
        "   background-color = transparent;"
        "   color: #ffffff;"
        "   font-size: 38px;"
        "   font-weight: 300;"
        "   border: none;"
        "   padding: 10px;"
        "}"
    );
    mainLayout->addWidget(display, 1);

    QGridLayout *gridLayout = new QGridLayout();
    gridLayout->setSpacing(12);

    const QString buttonLabels[5][4] = {
        {"AC", "%", "⌫", "÷"},
        {"7",  "8", "9",  "×"},
        {"4",  "5", "6",  "-"},
        {"1",  "2", "3",  "+"},
        {"00", "0", ",",  "="}
    };

    QString defaultBtnStyle =
        "QPushButton {"
        "   background-color: #262729;"
        "   color: #ffffff;"
        "   font-size: 24px;"
        "   font-weight: 500;"
        "   border-radius: 35px;"
        "   min-width: 70px;"
        "   min-height: 70px;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #383a3d;"
        "}";

    QString equalBtnStyle =
        "QPushButton {"
        "   background-color: #fa9d52;"
        "   color: #ffffff;"
        "   font-size: 28px;"
        "   font-weight: 500;"
        "   border-radius: 35px;"
        "   min-width: 70px;"
        "   min-height: 70px;"
        "}"
        "QPushButton:pressed {"
        "   background-color: #e0853c;"
        "}";

    for (int row = 0; row < 5; ++row) {
        for (int col = 0; col < 4; ++col) {
            QString text = buttonLabels[row][col];
            QPushButton *btn = new QPushButton(text, this);

            if (text == "=") {
                btn->setStyleSheet(equalBtnStyle);
            } else {
                btn->setStyleSheet(defaultBtnStyle);
            }

            gridLayout->addWidget(btn, row, col);
            connect(btn, &QPushButton::clicked, this, &Calculator::onButtonClicked);
        }
    }

    mainLayout->addLayout(gridLayout, 3);
}

void Calculator::onButtonClicked() {
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (!btn) return;

    QString text = btn->text();
    QString cur = display->text();

    if (text == "AC") {
        display->setText("0");
        firstOperand = 0.0;
        pendingOperator = "";
        waitingForOperand = true;
    }
    else if (text == "⌫") {
        if (cur == "Error" || cur.length() <= 1) {
            display->setText("0");
            pendingOperator = "";
            waitingForOperand = true;
        } else {
            if (cur.endsWith(" ")) {
                cur.chop(3);
                pendingOperator = "";
            } else {
                cur.chop(1);
            }
            display->setText(cur);
        }
    }
    else if (text == "%") {
        if (cur == "Error") return;
        double val = display->text().replace(',','.').toDouble() / 100;
        display->setText(QString::number(val).replace('.',','));
        firstOperand = val;
        pendingOperator = "";
        waitingForOperand = true;
    }
    else if (text == "+" || text == "-" || text == "×" || text == "÷") {
        if (cur == "Error") return;

        if (!pendingOperator.isEmpty()) {
            QStringList parts = cur.split(" ");
            if (parts.size() == 3 && !parts[2].isEmpty()) {
                double secondVal = parts[2].replace(',','.').toDouble();
                calculate(secondVal, pendingOperator);
            }
        } else {
            firstOperand = cur.replace(',','.').toDouble();
        }

        pendingOperator = (text == "-") ? "-" : text;
        display->setText(QString::number(firstOperand).replace(',','.') + " " + pendingOperator + " ");
        waitingForOperand = false;
    }
    else if (text == "=") {
        if (cur == "Error" || pendingOperator.isEmpty()) return;

        QStringList parts = cur.split(" ");
        if (parts.size() == 3 && !parts[2].isEmpty()) {
            double secondVal = parts[2].replace(',','.').toDouble();
            calculate(secondVal, pendingOperator);
            pendingOperator = "";
            waitingForOperand = true;
        }
    }
    else if (text == ",") {
        if (cur == "Error" || waitingForOperand) {
            display->setText("0,");
            waitingForOperand = false;
            return;
        }

        QString lastPart = cur.split(" ").last();
        if (!lastPart.contains(",")) {
            display->setText(cur + ",");
        }
    }
    else {
        if (cur == "Error" || cur == "0" || waitingForOperand) {
            display->setText(text == "00" ? "0" : text);
            waitingForOperand = false;
        } else {
            display->setText(cur + text);
        }
    }
}

void Calculator::calculate(double rightOperand, const QString &op) {
    if (op == "+") {
        firstOperand += rightOperand;
    } else if (op == "-") {
        firstOperand -= rightOperand;
    } else if (op == "×") {
        firstOperand *= rightOperand;
    } else if (op == "÷") {
        if (rightOperand == 0.0) {
            display->setText("Error");
            pendingOperator = "";
            waitingForOperand = true;
            return;
        }
        firstOperand /= rightOperand;
    }
    display->setText(QString::number(firstOperand).replace('.',','));
}

Calculator::~Calculator() = default;
