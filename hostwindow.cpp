#include "hostwindow.h"
#include "StudentRecord.h"

#include <QLabel>
#include <QLineEdit>
#include <QTextEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QMessageBox>
#include <QTime>
#include <QTimer>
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

HostWindow::HostWindow(
    Student &student,
    QWidget *parent)
    : QWidget(parent),
    currentStudent(student)
{
    setWindowTitle("Break Buddy - Host a Break");

    resize(900, 750);
    setMinimumSize(700, 650);

    // Page styling
    setStyleSheet(R"(
        QWidget {
            background-color: #F5F0FA;
            color: #402060;
            font-family: Arial;
        }

        QFrame#hostCard {
            background-color: white;
            border-radius: 18px;
        }

        QLabel {
            background-color: transparent;
        }

        QLineEdit, QTextEdit {
            background-color: white;
            border: 1px solid #D3C9E3;
            border-radius: 10px;
            padding: 12px;
            font-size: 15px;
            color: #402060;
        }

        QLineEdit:focus, QTextEdit:focus {
            border: 2px solid #7040A0;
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

        QPushButton:disabled {
            background-color: #D5C7E3;
            color: white;
        }

        QPushButton#cancelButton {
            background-color: white;
            color: #7040A0;
            border: 1px solid #7040A0;
        }

        QPushButton#cancelButton:hover {
            background-color: #E9DDF5;
        }

        QPushButton#cancelButton:disabled {
            color: #B5A5C5;
            border: 1px solid #D5C7E3;
        }
    )");

    // Main layout
    QVBoxLayout *mainLayout =
        new QVBoxLayout(this);

    mainLayout->setContentsMargins(
        35, 25, 35, 25);

    mainLayout->setSpacing(18);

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

    // Centered hosting card
    QFrame *card = new QFrame();

    card->setObjectName("hostCard");
    card->setMaximumWidth(600);

    QVBoxLayout *cardLayout =
        new QVBoxLayout(card);

    cardLayout->setContentsMargins(
        30, 25, 30, 25);

    cardLayout->setSpacing(14);

    // Page title
    QLabel *titleLabel =
        new QLabel("Host a Break");

    titleLabel->setStyleSheet(
        "font-size: 28px;"
        "font-weight: bold;"
        );

    cardLayout->addWidget(titleLabel);

    // Description
    QLabel *descriptionLabel = new QLabel(
        "Create a meeting spot for other students to join."
        );

    descriptionLabel->setWordWrap(true);

    descriptionLabel->setStyleSheet(
        "font-size: 15px;"
        "color: #78638D;"
        );

    cardLayout->addWidget(descriptionLabel);

    // Saved availability
    availabilityLabel = new QLabel();

    availabilityLabel->setWordWrap(true);

    availabilityLabel->setStyleSheet(
        "background-color: #E9DDF5;"
        "border-radius: 12px;"
        "padding: 15px;"
        "font-size: 15px;"
        );

    cardLayout->addWidget(availabilityLabel);

    // Hosting status
    statusLabel = new QLabel();

    statusLabel->setWordWrap(true);

    statusLabel->setStyleSheet(
        "font-size: 14px;"
        "font-weight: bold;"
        "color: #7040A0;"
        );

    cardLayout->addWidget(statusLabel);

    // Meeting spot
    QLabel *spotLabel =
        new QLabel("Meeting Spot *");

    spotLabel->setStyleSheet(
        "font-size: 15px;"
        "font-weight: bold;"
        );

    cardLayout->addWidget(spotLabel);

    meetingSpotInput = new QLineEdit();

    meetingSpotInput->setPlaceholderText(
        "e.g. Library, second floor"
        );

    meetingSpotInput->setMaxLength(100);

    cardLayout->addWidget(meetingSpotInput);

    // Optional note
    QLabel *noteLabel =
        new QLabel("Note (Optional)");

    noteLabel->setStyleSheet(
        "font-size: 15px;"
        "font-weight: bold;"
        );

    cardLayout->addWidget(noteLabel);

    noteInput = new QTextEdit();

    noteInput->setAcceptRichText(false);

    noteInput->setPlaceholderText(
        "What would you like to do during your break?"
        );

    noteInput->setFixedHeight(90);

    cardLayout->addWidget(noteInput);

    // Publish button
    publishButton =
        new QPushButton("Publish Break");

    cardLayout->addWidget(publishButton);

    // Cancel hosting button
    cancelButton =
        new QPushButton("Cancel Hosted Break");

    cancelButton->setObjectName("cancelButton");

    cardLayout->addWidget(cancelButton);

    // Center the card
    QHBoxLayout *centerLayout =
        new QHBoxLayout();

    centerLayout->addStretch();
    centerLayout->addWidget(card, 1);
    centerLayout->addStretch();

    mainLayout->addStretch();
    mainLayout->addLayout(centerLayout);
    mainLayout->addStretch();

    // Button connections
    connect(backButton,
            &QPushButton::clicked,
            this,
            &QWidget::close);

    connect(publishButton,
            &QPushButton::clicked,
            this,
            &HostWindow::publishBreak);

    connect(cancelButton,
            &QPushButton::clicked,
            this,
            &HostWindow::cancelHostedBreak);

    // Load existing hosting information
    loadHostedBreak();

    refreshStatus();

    // Automatically check for expiration
    QTimer *timer = new QTimer(this);

    connect(timer,
            &QTimer::timeout,
            this,
            &HostWindow::refreshStatus);

    timer->start(1000);
}

// Display current availability and hosting status
void HostWindow::refreshStatus()
{
    BreakSlot slot =
        currentStudent.getAvailability();

    if (!slot.isAvailable())
    {
        availabilityLabel->setText(
            "Your Availability\n"
            "No active break scheduled."
            );

        statusLabel->setText(
            "Please set your availability before hosting."
            );

        meetingSpotInput->setEnabled(false);
        noteInput->setEnabled(false);
        publishButton->setEnabled(false);
        cancelButton->setEnabled(false);

        return;
    }

    availabilityLabel->setText(
        "Your Availability\n" +
        QString::fromStdString(
            slot.getBuilding()) +
        " | " +
        formatTime(slot.getStartTime()) +
        " - " +
        formatTime(slot.getEndTime())
        );

    meetingSpotInput->setEnabled(true);
    noteInput->setEnabled(true);
    publishButton->setEnabled(true);

    if (slot.getIsHost())
    {
        statusLabel->setText(
            "Status: Your hosted break is published."
            );

        publishButton->setText("Update Hosted Break");

        cancelButton->setEnabled(true);
    }
    else
    {
        statusLabel->setText(
            "Status: You are not hosting a break."
            );

        publishButton->setText("Publish Break");

        cancelButton->setEnabled(false);
    }
}

// Load previously saved hosting information
void HostWindow::loadHostedBreak()
{
    BreakSlot slot =
        currentStudent.getAvailability();

    if (slot.isAvailable() && slot.getIsHost())
    {
        meetingSpotInput->setText(
            QString::fromStdString(
                slot.getMeetingSpot())
            );

        noteInput->setPlainText(
            QString::fromStdString(
                slot.getNote())
            );
    }
}

// Save availability to student records
void HostWindow::persistAvailability(
    const BreakSlot &slot)
{
    StudentRecord record;

    vector<Student> students =
        record.readRecords();

    bool found = false;

    for (Student &student : students)
    {
        if (student.getID() ==
            currentStudent.getID())
        {
            student.setAvailability(slot);

            found = true;
            break;
        }
    }

    if (!found)
    {
        throw std::runtime_error(
            "Student account could not be found."
            );
    }

    vector<Student*> studentPointers;

    for (Student &student : students)
    {
        studentPointers.push_back(&student);
    }

    // Save updated records
    record.writeRecords(studentPointers);

    // Update current logged-in student
    currentStudent.setAvailability(slot);
}

// Publish or update a hosted break
void HostWindow::publishBreak()
{
    BreakSlot currentSlot =
        currentStudent.getAvailability();

    if (!currentSlot.isAvailable())
    {
        QMessageBox::warning(
            this,
            "Availability Required",
            "Please set your availability first."
            );

        refreshStatus();

        return;
    }

    QString meetingSpot =
        meetingSpotInput->text().simplified();

    QString note =
        noteInput->toPlainText().trimmed();

    // Validate meeting spot
    if (meetingSpot.isEmpty())
    {
        QMessageBox::warning(
            this,
            "Meeting Spot Required",
            "Please enter a meeting spot."
            );

        meetingSpotInput->setFocus();

        return;
    }

    // Validate note length
    if (note.length() > 300)
    {
        QMessageBox::warning(
            this,
            "Note Too Long",
            "Please keep your note within 300 characters."
            );

        return;
    }

    try
    {
        bool alreadyHosting =
            currentSlot.getIsHost();

        BreakSlot hostedSlot;

        hostedSlot.setAvailability(
            currentSlot.getBuilding(),
            currentSlot.getStartTime(),
            currentSlot.getEndTime(),
            true,
            meetingSpot.toStdString(),
            note.toStdString(),
            currentSlot.getDate()
            );

        persistAvailability(hostedSlot);

        refreshStatus();

        emit availabilityChanged();

        QMessageBox::information(
            this,
            "Success",
            alreadyHosting
                ? "Your hosted break has been updated."
                : "Your break has been published successfully."
            );
    }
    catch (const std::exception &error)
    {
        QMessageBox::critical(
            this,
            "Unable to Publish",
            QString::fromStdString(error.what())
            );
    }
}

// Cancel hosting while preserving availability
void HostWindow::cancelHostedBreak()
{
    BreakSlot currentSlot =
        currentStudent.getAvailability();

    if (!currentSlot.isAvailable() ||
        !currentSlot.getIsHost())
    {
        refreshStatus();
        return;
    }

    QMessageBox::StandardButton answer =
        QMessageBox::question(
            this,
            "Cancel Hosted Break",
            "Are you sure you want to cancel your hosted break?\n\n"
            "Your regular availability will remain saved.",
            QMessageBox::Yes | QMessageBox::No,
            QMessageBox::No
            );

    if (answer != QMessageBox::Yes)
    {
        return;
    }

    try
    {
        BreakSlot regularSlot;

        regularSlot.setAvailability(
            currentSlot.getBuilding(),
            currentSlot.getStartTime(),
            currentSlot.getEndTime(),
            false,
            "",
            "",
            currentSlot.getDate()
            );

        persistAvailability(regularSlot);

        meetingSpotInput->clear();
        noteInput->clear();

        refreshStatus();

        emit availabilityChanged();

        QMessageBox::information(
            this,
            "Hosting Cancelled",
            "Your hosted break has been cancelled."
            );
    }
    catch (const std::exception &error)
    {
        QMessageBox::critical(
            this,
            "Unable to Cancel",
            QString::fromStdString(error.what())
            );
    }
}