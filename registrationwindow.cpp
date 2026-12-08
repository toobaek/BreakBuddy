#include "registrationwindow.h"
#include "ui_registrationwindow.h"
#include "Student.h"
#include "StudentRecord.h"
#include <QMessageBox>
#include <QRegularExpression>
#include <exception>
#include <QStringList>
// Format names
static QString formatName(QString name)
{
    name = name.simplified();

    QStringList words = name.split(' ');

    for (QString &word : words)
    {
        if (!word.isEmpty())
        {
            word[0] = word.at(0).toUpper();
        }
    }

    return words.join(" ");
}

RegistrationWindow::RegistrationWindow(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::RegistrationWindow)
{
    ui->setupUi(this);
}

RegistrationWindow::~RegistrationWindow()
{
    delete ui;
}

void RegistrationWindow::on_BackToLoginPushButton_clicked()
{
    this->close();
}

void RegistrationWindow::on_createAccountButton_clicked()
{
    QString firstName = formatName(
        ui->firstNameInput->text());

    QString lastName = formatName(
        ui->lastNameInput->text());

    QString email =
        ui->emailInput->text().trimmed().toLower();

    QString studentID =
        ui->studentIDInput->text().trimmed();

    // Check for empty fields
    if (firstName.isEmpty() || lastName.isEmpty() ||
        email.isEmpty() || studentID.isEmpty())
    {
        QMessageBox::warning(this, "Error",
                             "Please fill in all fields.");
        return;
    }

    // Validate names
    QRegularExpression namePattern(
        R"(^\p{L}[\p{L}\p{M}]*(?:[ '\x{2019}-]\p{L}[\p{L}\p{M}]*)*$)");

    if (!namePattern.match(firstName).hasMatch() ||
        !namePattern.match(lastName).hasMatch())
    {
        QMessageBox::warning(this, "Error",
                             "Please enter a valid name.");
        return;
    }

    // Validate email format
    QRegularExpression emailPattern(
        R"(^[^\s@]+@[^\s@]+\.[^\s@]+$)");

    if (!emailPattern.match(email).hasMatch())
    {
        QMessageBox::warning(this, "Error",
                             "Please enter a valid email.");
        return;
    }

    // Validate student ID
    QRegularExpression idPattern("^[0-9]{8}$");

    if (!idPattern.match(studentID).hasMatch())
    {
        QMessageBox::warning(this, "Error",
                             "Student ID must contain 8 digits.");
        return;
    }

    // Show formatted information for confirmation
    QMessageBox::StandardButton confirmation =
        QMessageBox::question(
            this,
            "Confirm Information",
            "Name: " + firstName + " " + lastName +
                "\nEmail: " + email +
                "\nStudent ID: " + studentID +
                "\n\nIs this information correct?",
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No
            );

    if (confirmation != QMessageBox::Yes)
    {
        return;
    }

    try
    {
        // Load existing student records
        StudentRecord record;
        vector<Student> students = record.readRecords();

        // Check for duplicate accounts
        for (const Student& student : students)
        {
            if (student.getID() == studentID.toStdString())
            {
                QMessageBox::warning(
                    this, "Error",
                    "Student ID already registered.");
                return;
            }

            if (QString::fromStdString(student.getEmail())
                    .compare(email, Qt::CaseInsensitive) == 0)
            {
                QMessageBox::warning(
                    this, "Error",
                    "Email already registered.");
                return;
            }
        }

        // Create a new student object
        Student newStudent(
            studentID.toStdString(),
            firstName.toStdString(),
            lastName.toStdString(),
            email.toStdString()
            );

        // Add the new student
        students.push_back(newStudent);

        // Create a vector of student pointers
        vector<Student*> studentPointers;

        for (Student& student : students)
        {
            studentPointers.push_back(&student);
        }

        // Save all student records
        record.writeRecords(studentPointers);

        QMessageBox::information(
            this, "Success",
            "Account created successfully!");

        this->close();
    }
    catch (const std::exception& e)
    {
        QMessageBox::critical(
            this, "Error",
            QString::fromStdString(e.what()));
    }
}