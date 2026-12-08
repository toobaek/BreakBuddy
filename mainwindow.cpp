#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "registrationwindow.h"
#include "dashboardwindow.h"
#include "Student.h"
#include "StudentRecord.h"
#include <QMessageBox>
#include <QRegularExpression>
#include <exception>

// Custom popup function
static void showMessage(QWidget *parent,
                        const QString &title,
                        const QString &text)
{
    QMessageBox message(parent);

    message.setWindowTitle(title);
    message.setText(text);
    message.setIcon(QMessageBox::NoIcon);
    message.setStandardButtons(QMessageBox::Ok);

    message.setStyleSheet(
        "QMessageBox {"
        "background-color: #F5F0FA;"
        "}"
        "QLabel {"
        "color: #402060;"
        "font-size: 16px;"
        "}"
        "QPushButton {"
        "background-color: #7040A0;"
        "color: white;"
        "border: none;"
        "border-radius: 8px;"
        "padding: 10px 25px;"
        "}"
        "QPushButton:hover {"
        "background-color: #593080;"
        "}"
        );

    message.exec();
}

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}

MainWindow::~MainWindow()
{
    delete ui;
}

// Open registration window
void MainWindow::on_createButton_clicked()
{
    RegistrationWindow *registration =
        new RegistrationWindow();

    registration->setAttribute(Qt::WA_DeleteOnClose);

    registration->show();
}

// Login functionality
void MainWindow::on_loginButton_clicked()
{
    QString studentID = ui->inputID->text().trimmed();

    // Check for empty input
    if (studentID.isEmpty())
    {
        showMessage(this, "Error",
                    "Please enter your Student ID.");
        return;
    }

    // Validate student ID
    QRegularExpression idPattern("^[0-9]{8}$");

    if (!idPattern.match(studentID).hasMatch())
    {
        showMessage(this, "Error",
                    "Student ID must contain 8 digits.");
        return;
    }

    try
    {
        // Load registered students
        StudentRecord record;
        vector<Student> students = record.readRecords();

        // Search for the student
        for (const Student& student : students)
        {
            if (student.getID() == studentID.toStdString())
            {
                // Create dashboard for logged-in student
                DashboardWindow *dashboard =
                    new DashboardWindow(student, this);

                dashboard->setWindowFlag(Qt::Window, true);

                dashboard->setAttribute(
                    Qt::WA_DeleteOnClose
                    );

                // Return to login when dashboard closes
                connect(dashboard, &QObject::destroyed,
                        this, [this]()
                        {
                            ui->inputID->clear();
                            this->show();
                        });

                // Open dashboard
                dashboard->show();

                // Hide login window
                this->hide();

                return;
            }
        }

        // Student not found
        showMessage(this, "Login Failed",
                    "Account not found. Please register first.");
    }
    catch (const std::exception& e)
    {
        showMessage(this, "Error",
                    QString::fromStdString(e.what()));
    }
}