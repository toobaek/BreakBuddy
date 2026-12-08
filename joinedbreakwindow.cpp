
#include "joinedbreakwindow.h"
#include "StudentRecord.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QMessageBox>
#include <QStringList>
#include <QTime>
#include <QTimer>
#include <algorithm>
#include <stdexcept>

// Convert minutes into readable time
static QString formatTime(int minutes)
{
    if (minutes == 1440)
    {
        return "12:00 AM";
    }

    return QTime(minutes / 60, minutes % 60)
        .toString("hh:mm AP");
}

// Format student name
static QString formatName(QString name)
{
    QStringList words =
        name.simplified().toLower().split(' ');

    for (QString &word : words)
    {
        if (!word.isEmpty())
        {
            word[0] = word.at(0).toUpper();
        }
    }

    return words.join(" ");
}

JoinedBreakWindow::JoinedBreakWindow(
    Student &student,
    QWidget *parent)
    : QWidget(parent),
    currentStudent(student)
{
    setWindowTitle("Break Buddy - My Joined Break");

    resize(900, 700);
    setMinimumSize(700, 600);

    // Page styling
    setStyleSheet(R"(
        QWidget {
            background-color: #F5F0FA;
            color: #402060;
            font-family: Arial;
        }

        QLabel {
            background-color: transparent;
        }

        QPushButton {
            background-color: #7040A0;
            color: white;
            border: none;
            border-radius: 12px;
            padding: 14px;
            font-size: 15px;
            font-weight: bold;
        }

        QPushButton:hover {
            background-color: #593080;
        }

        QFrame#joinedCard {
            background-color: white;
            border-radius: 18px;
        }

        QPushButton#leaveButton {
            background-color: white;
            color: #7040A0;
            border: 1px solid #7040A0;
        }

        QPushButton#leaveButton:hover {
            background-color: #E9DDF5;
        }
    )");

    // Main layout
    QVBoxLayout *mainLayout =
        new QVBoxLayout(this);

    mainLayout->setContentsMargins(
        35, 25, 35, 25);

    mainLayout->setSpacing(20);

    // Header
    QHBoxLayout *headerLayout =
        new QHBoxLayout();

    QLabel *brandLabel =
        new QLabel("Break Buddy");

    brandLabel->setStyleSheet(
        "font-size: 26px;"
        "font-weight: bold;"
        );

    QPushButton *backButton =
        new QPushButton("Back to Dashboard");

    headerLayout->addWidget(brandLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(backButton);

    mainLayout->addLayout(headerLayout);

    // Centered content card
    mainLayout->addStretch();

    QHBoxLayout *centerLayout =
        new QHBoxLayout();

    QFrame *card = new QFrame();

    card->setObjectName("joinedCard");
    card->setMaximumWidth(650);

    contentLayout = new QVBoxLayout(card);

    contentLayout->setContentsMargins(
        30, 30, 30, 30);

    contentLayout->setSpacing(15);

    centerLayout->addStretch();
    centerLayout->addWidget(card, 1);
    centerLayout->addStretch();

    mainLayout->addLayout(centerLayout);
    mainLayout->addStretch();

    // Back button
    connect(backButton,
            &QPushButton::clicked,
            this,
            &QWidget::close);

    // Load joined break information
    loadJoinedBreak();
}

// Load joined break details
void JoinedBreakWindow::loadJoinedBreak()
{
    // Remove previous content
    QLayoutItem *item;

    while ((item = contentLayout->takeAt(0)))
    {
        if (item->widget())
        {
            item->widget()->hide();
            item->widget()->deleteLater();
        }

        delete item;
    }

    // Page title
    QLabel *titleLabel =
        new QLabel("My Joined Break");

    titleLabel->setStyleSheet(
        "font-size: 28px;"
        "font-weight: bold;"
        );

    contentLayout->addWidget(titleLabel);

    QLabel *subtitleLabel =
        new QLabel(
            "View your joined break and meeting details."
            );

    subtitleLabel->setWordWrap(true);

    subtitleLabel->setStyleSheet(
        "font-size: 15px;"
        "color: #78638D;"
        );

    contentLayout->addWidget(subtitleLabel);

    // Helper function for displaying details
    auto addDetail = [this](QString text)
    {
        QLabel *label = new QLabel(text);

        label->setTextFormat(Qt::PlainText);
        label->setWordWrap(true);

        label->setStyleSheet(
            "font-size: 16px;"
            );

        contentLayout->addWidget(label);
    };

    try
    {
        StudentRecord record;

        vector<Student> students =
            record.readRecords();

        Student *participant = nullptr;
        Student *host = nullptr;

        // Find current student
        for (Student &student : students)
        {
            if (student.getID() ==
                currentStudent.getID())
            {
                participant = &student;
                break;
            }
        }

        if (participant == nullptr)
        {
            throw std::runtime_error(
                "Student account could not be found."
                );
        }

        // Update current student
        currentStudent = *participant;

        // Check whether student has joined a break
        if (!currentStudent.hasJoinedBreak())
        {
            QLabel *emptyLabel = new QLabel(
                "You have not joined any break.\n\n"
                "Go to Find a Buddy to join "
                "an available student."
                );

            emptyLabel->setWordWrap(true);
            emptyLabel->setAlignment(Qt::AlignCenter);

            emptyLabel->setStyleSheet(
                "background-color: #E9DDF5;"
                "border-radius: 12px;"
                "padding: 25px;"
                "font-size: 16px;"
                );

            contentLayout->addWidget(emptyLabel);

            return;
        }

        // Find host
        for (Student &student : students)
        {
            if (student.getID() ==
                currentStudent.getJoinedHostID())
            {
                host = &student;
                break;
            }
        }

        if (host == nullptr)
        {
            throw std::runtime_error(
                "The hosted break is no longer available."
                );
        }

        BreakSlot hostSlot =
            host->getAvailability();

        BreakSlot participantSlot =
            currentStudent.getAvailability();

        // Joined status
        QLabel *statusLabel =
            new QLabel("Status: Break Joined");

        statusLabel->setStyleSheet(
            "background-color: #E9DDF5;"
            "border-radius: 10px;"
            "padding: 14px;"
            "font-size: 16px;"
            "font-weight: bold;"
            );

        contentLayout->addWidget(statusLabel);

        // Host name
        QLabel *nameLabel = new QLabel(
            formatName(
                QString::fromStdString(
                    host->getFullName())
                )
            );

        nameLabel->setTextFormat(Qt::PlainText);

        nameLabel->setStyleSheet(
            "font-size: 24px;"
            "font-weight: bold;"
            );

        contentLayout->addWidget(nameLabel);

        // Host major
        QString major =
            QString::fromStdString(
                host->getMajor());

        if (major.isEmpty())
        {
            major = "Not specified";
        }

        addDetail("Major: " + major);

        // Building
        addDetail(
            "Building: " +
            QString::fromStdString(
                hostSlot.getBuilding())
            );

        // Meeting spot
        addDetail(
            "Meeting Spot: " +
            QString::fromStdString(
                hostSlot.getMeetingSpot())
            );

        // Hosted break time
        addDetail(
            "Hosted Break: " +
            formatTime(hostSlot.getStartTime()) +
            " - " +
            formatTime(hostSlot.getEndTime())
            );

        // Calculate matching time
        int overlapStart =
            std::max(
                participantSlot.getStartTime(),
                hostSlot.getStartTime()
                );

        int overlapEnd =
            std::min(
                participantSlot.getEndTime(),
                hostSlot.getEndTime()
                );

        addDetail(
            "Matching Time: " +
            formatTime(overlapStart) +
            " - " +
            formatTime(overlapEnd)
            );

        // Find shared interests
        QStringList sharedInterests;

        for (const string &interest1 :
             currentStudent.getInterests())
        {
            for (const string &interest2 :
                 host->getInterests())
            {
                if (interest1 == interest2)
                {
                    sharedInterests.append(
                        QString::fromStdString(
                            interest1)
                        );

                    break;
                }
            }
        }

        addDetail(
            "Shared Interests: " +
            (sharedInterests.isEmpty()
                 ? QString("None listed")
                 : sharedInterests.join(", "))
            );

        // Optional host note
        if (!hostSlot.getNote().empty())
        {
            addDetail(
                "Note: " +
                QString::fromStdString(
                    hostSlot.getNote())
                );
        }

        // Leave Break button
        QPushButton *leaveButton =
            new QPushButton("Leave Break");

        leaveButton->setObjectName("leaveButton");

        contentLayout->addWidget(leaveButton);

        connect(leaveButton,
                &QPushButton::clicked,
                this,
                &JoinedBreakWindow::leaveJoinedBreak);
    }
    catch (const std::exception &error)
    {
        addDetail(
            QString::fromStdString(error.what())
            );
    }
}

// Leave joined break
void JoinedBreakWindow::leaveJoinedBreak()
{
    QMessageBox::StandardButton answer =
        QMessageBox::question(
            this,
            "Leave Break",
            "Are you sure you want to leave this break?",
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No
            );

    if (answer != QMessageBox::Yes)
    {
        return;
    }

    try
    {
        StudentRecord record;

        vector<Student> students =
            record.readRecords();

        Student *participant = nullptr;

        // Find current student
        for (Student &student : students)
        {
            if (student.getID() ==
                currentStudent.getID())
            {
                participant = &student;
                break;
            }
        }

        if (participant == nullptr)
        {
            throw std::runtime_error(
                "Student account could not be found."
                );
        }

        // Remove joined break information
        participant->leaveBreak();

        // Create student pointer vector
        vector<Student*> studentPointers;

        for (Student &student : students)
        {
            studentPointers.push_back(&student);
        }

        // Save updated records
        record.writeRecords(studentPointers);

        // Update current student
        currentStudent = *participant;

        QMessageBox::information(
            this,
            "Break Left",
            "You have successfully left the break."
            );
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(
            this,
            "Unable to Leave",
            QString::fromStdString(error.what())
            );
    }

    // Update page after leaving the break
    QTimer::singleShot(
        0,
        this,
        &JoinedBreakWindow::loadJoinedBreak
        );
}
