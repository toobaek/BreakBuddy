#include "profilewindow.h"
#include "StudentRecord.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QMessageBox>
#include <exception>

ProfileWindow::ProfileWindow(Student &student,
                             QWidget *parent)
    : QWidget(parent),
    currentStudent(student)
{
    setWindowTitle("Break Buddy - My Profile");
    resize(900, 700);
    setMinimumSize(550, 600);

    // Purple theme
    setStyleSheet(R"(
        QWidget {
            background-color: #F5F0FA;
            color: #402060;
            font-family: Arial;
        }

        QLabel {
            background-color: transparent;
        }

        QFrame#profileCard {
            background-color: white;
            border-radius: 20px;
        }

        QLineEdit, QListWidget {
            background-color: white;
            color: #402060;
            border: 1px solid #D3C9E3;
            border-radius: 10px;
            padding: 10px;
            font-size: 15px;
        }

        QListWidget::item {
            padding: 8px;
        }

        QListWidget::item:selected {
            background-color: #E9DDF5;
            color: #402060;
        }

        QPushButton {
            background-color: #7040A0;
            color: white;
            border: none;
            border-radius: 10px;
            padding: 12px;
            font-size: 15px;
            font-weight: bold;
        }

        QPushButton:hover {
            background-color: #593080;
        }

        QPushButton#backButton {
            background-color: white;
            color: #7040A0;
            border: 1px solid #7040A0;
        }

        QMessageBox QLabel {
            color: #402060;
        }
    )");

    // Main layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    mainLayout->setContentsMargins(30, 25, 30, 25);
    mainLayout->setSpacing(20);

    // Header
    QHBoxLayout *headerLayout = new QHBoxLayout();

    QLabel *title = new QLabel("Break Buddy");

    title->setStyleSheet(
        "font-size: 30px; font-weight: bold;"
        );

    QPushButton *backButton =
        new QPushButton("Back to Dashboard");

    backButton->setObjectName("backButton");

    headerLayout->addWidget(title);
    headerLayout->addStretch();
    headerLayout->addWidget(backButton);

    mainLayout->addLayout(headerLayout);

    // Profile card
    QFrame *profileCard = new QFrame();

    profileCard->setObjectName("profileCard");
    profileCard->setMaximumWidth(650);

    QVBoxLayout *profileLayout =
        new QVBoxLayout(profileCard);

    profileLayout->setContentsMargins(30, 25, 30, 25);
    profileLayout->setSpacing(12);

    // Format first and last names
    QString firstName =
        QString::fromStdString(
            currentStudent.getFirstName()
            ).toLower();

    QString lastName =
        QString::fromStdString(
            currentStudent.getLastName()
            ).toLower();

    if (!firstName.isEmpty())
    {
        firstName[0] = firstName.at(0).toUpper();
    }

    if (!lastName.isEmpty())
    {
        lastName[0] = lastName.at(0).toUpper();
    }

    // Display full name
    QLabel *nameLabel = new QLabel(
        firstName + " " + lastName
        );

    nameLabel->setStyleSheet(
        "font-size: 28px; font-weight: bold;"
        );

    profileLayout->addWidget(nameLabel);

    QLabel *subtitle = new QLabel("Student Profile");

    subtitle->setStyleSheet(
        "font-size: 15px; color: #78638D;"
        );

    profileLayout->addWidget(subtitle);

    // Display student ID
    QLabel *idLabel = new QLabel(
        "Student ID: " +
        QString::fromStdString(currentStudent.getID())
        );

    profileLayout->addWidget(idLabel);

    // Display email
    QLabel *emailLabel = new QLabel(
        "Email: " +
        QString::fromStdString(currentStudent.getEmail())
        );

    profileLayout->addWidget(emailLabel);

    // Major
    QLabel *majorLabel = new QLabel("Major");

    majorLabel->setStyleSheet(
        "font-size: 16px; font-weight: bold;"
        );

    profileLayout->addWidget(majorLabel);

    majorInput = new QLineEdit();

    majorInput->setPlaceholderText("Enter your major");

    majorInput->setText(
        QString::fromStdString(currentStudent.getMajor())
        );

    profileLayout->addWidget(majorInput);

    // Interests
    QLabel *interestsLabel = new QLabel("My Interests");

    interestsLabel->setStyleSheet(
        "font-size: 16px; font-weight: bold;"
        );

    profileLayout->addWidget(interestsLabel);

    interestList = new QListWidget();

    interestList->setMinimumHeight(100);

    // Load existing interests
    for (const string &interest :
         currentStudent.getInterests())
    {
        interestList->addItem(
            QString::fromStdString(interest)
            );
    }

    profileLayout->addWidget(interestList);

    // Add interest section
    QHBoxLayout *interestLayout = new QHBoxLayout();

    interestInput = new QLineEdit();

    interestInput->setPlaceholderText(
        "Enter an interest"
        );

    QPushButton *addButton =
        new QPushButton("+ Add");

    interestLayout->addWidget(interestInput);
    interestLayout->addWidget(addButton);

    profileLayout->addLayout(interestLayout);

    // Remove interest button
    QPushButton *removeButton =
        new QPushButton("Remove Selected Interest");

    profileLayout->addWidget(removeButton);

    // Save button
    QPushButton *saveButton =
        new QPushButton("Save Changes");

    profileLayout->addWidget(saveButton);

    // Center profile card
    QHBoxLayout *centerLayout = new QHBoxLayout();

    centerLayout->addStretch();
    centerLayout->addWidget(profileCard, 1);
    centerLayout->addStretch();

    mainLayout->addLayout(centerLayout, 1);

    // Connect buttons
    connect(addButton, &QPushButton::clicked,
            this, &ProfileWindow::addInterest);

    connect(removeButton, &QPushButton::clicked,
            this, &ProfileWindow::removeInterest);

    connect(saveButton, &QPushButton::clicked,
            this, &ProfileWindow::saveProfile);

    connect(backButton, &QPushButton::clicked,
            this, &QWidget::close);
}

// Add interest to the displayed list
void ProfileWindow::addInterest()
{
    QString interest = interestInput->text().trimmed();

    if (interest.isEmpty())
    {
        QMessageBox::warning(
            this, "Error",
            "Please enter an interest."
            );

        return;
    }

    // Prevent duplicate interests
    for (int i = 0; i < interestList->count(); i++)
    {
        if (interestList->item(i)->text()
                .compare(interest, Qt::CaseInsensitive) == 0)
        {
            QMessageBox::warning(
                this, "Error",
                "This interest already exists."
                );

            return;
        }
    }

    interestList->addItem(interest);
    interestInput->clear();
}

// Remove selected interest
void ProfileWindow::removeInterest()
{
    int row = interestList->currentRow();

    if (row == -1)
    {
        QMessageBox::warning(
            this, "Error",
            "Please select an interest to remove."
            );

        return;
    }

    delete interestList->takeItem(row);
}

// Save profile changes
void ProfileWindow::saveProfile()
{
    try
    {
        StudentRecord record;

        vector<Student> students =
            record.readRecords();

        bool found = false;

        // Find the logged-in student
        for (Student &student : students)
        {
            if (student.getID() ==
                currentStudent.getID())
            {
                // Update major
                student.setMajor(
                    majorInput->text()
                        .trimmed().toStdString()
                    );

                // Remove previous interests
                for (const string &interest :
                     student.getInterests())
                {
                    student.removeInterest(interest);
                }

                // Save updated interests
                for (int i = 0;
                     i < interestList->count(); i++)
                {
                    student.addInterest(
                        interestList->item(i)
                            ->text().toStdString()
                        );
                }

                found = true;
                break;
            }
        }

        if (!found)
        {
            QMessageBox::warning(
                this, "Error",
                "Student account not found."
                );

            return;
        }

        // Convert student objects to pointers
        vector<Student*> studentPointers;

        for (Student &student : students)
        {
            studentPointers.push_back(&student);
        }

        // Save records to file
        record.writeRecords(studentPointers);

        // Update dashboard's student profile
        for (const Student &student : students)
        {
            if (student.getID() ==
                currentStudent.getID())
            {
                currentStudent.setMajor(
                    student.getMajor()
                    );

                for (const string &interest :
                     currentStudent.getInterests())
                {
                    currentStudent.removeInterest(
                        interest
                        );
                }

                for (const string &interest :
                     student.getInterests())
                {
                    currentStudent.addInterest(
                        interest
                        );
                }

                break;
            }
        }

        QMessageBox::information(
            this, "Success",
            "Profile updated successfully!"
            );
    }
    catch (const std::exception &e)
    {
        QMessageBox::critical(
            this, "Error",
            QString::fromStdString(e.what())
            );
    }
}