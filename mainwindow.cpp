#include "mainwindow.h"

#include <QGridLayout>
#include <QVBoxLayout>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QWidget(parent)
{
    setWindowTitle("C++ Calculator");
    setFixedSize(350, 450);

    display = new QLineEdit(this);
    display->setReadOnly(true);
    display->setAlignment(Qt::AlignRight);
    display->setMinimumHeight(60);

    QString buttonStyle =
        "QPushButton {"
        "font-size: 20px;"
        "padding: 15px;"
        "}";

    QGridLayout *grid = new QGridLayout;

    QString buttons[4][4] = {
        {"7", "8", "9", "/"},
        {"4", "5", "6", "*"},
        {"1", "2", "3", "-"},
        {"0", "C", "=", "+"}
    };

    for (int row = 0; row < 4; row++)
    {
        for (int col = 0; col < 4; col++)
        {
            QPushButton *button =
                new QPushButton(buttons[row][col], this);

            button->setStyleSheet(buttonStyle);

            grid->addWidget(button, row, col);

            connect(button, &QPushButton::clicked,
                    this, &MainWindow::buttonClicked);
        }
    }

    QVBoxLayout *layout = new QVBoxLayout(this);

    layout->addWidget(display);
    layout->addLayout(grid);

    setLayout(layout);
}

void MainWindow::buttonClicked()
{
    QPushButton *button =
        qobject_cast<QPushButton *>(sender());

    if (!button)
        return;

    QString value = button->text();

    if (value == "C")
    {
        display->clear();
    }
    else if (value == "=")
    {
        calculate();
    }
    else
    {
        display->setText(display->text() + value);
    }
}

void MainWindow::calculate()
{
    QString expression = display->text();

    double a;
    double b;
    QChar operation;

    if (expression.contains("+"))
    {
        operation = '+';
    }
    else if (expression.contains("-"))
    {
        operation = '-';
    }
    else if (expression.contains("*"))
    {
        operation = '*';
    }
    else if (expression.contains("/"))
    {
        operation = '/';
    }
    else
    {
        return;
    }

    QStringList parts = expression.split(operation);

    if (parts.size() != 2)
        return;

    a = parts[0].toDouble();
    b = parts[1].toDouble();

    double result = 0;

    switch (operation.toLatin1())
    {
    case '+':
        result = a + b;
        break;

    case '-':
        result = a - b;
        break;

    case '*':
        result = a * b;
        break;

    case '/':
        if (b == 0)
        {
            QMessageBox::warning(
                this,
                "Error",
                "Cannot divide by zero!"
                );
            return;
        }

        result = a / b;
        break;
    }

    display->setText(QString::number(result));
}