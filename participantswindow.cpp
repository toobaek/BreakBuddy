#include "participantswindow.h"
#include "StudentRecord.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QScrollArea>
#include <QStringList>
#include <QTime>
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

ParticipantsWindow::ParticipantsWindow(
    Student &student,
    QWidget *parent)
    : QWidget(parent),
    currentStudent(student)
{
    setWindowTitle("Break Buddy - My Participants");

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

        QFrame#participantCard {
            background-color: white;
            border-radius: 18px;
        }

        QScrollArea {
            border: none;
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

    // Page title
    QLabel *titleLabel =
        new QLabel("My Participants");

    titleLabel->setStyleSheet(
        "font-size: 30px;"
        "font-weight: bold;"
        );

    mainLayout->addWidget(titleLabel);

    // Page description
    QLabel *subtitleLabel =
        new QLabel(
            "View students who have joined your hosted break."
            );

    subtitleLabel->setWordWrap(true);

    subtitleLabel->setStyleSheet(
        "font-size: 16px;"
        "color: #78638D;"
        );

    mainLayout->addWidget(subtitleLabel);

    // Hosted break information
    hostingLabel = new QLabel();

    hostingLabel->setTextFormat(Qt::PlainText);
    hostingLabel->setWordWrap(true);

    hostingLabel->setStyleSheet(
        "background-color: #E9DDF5;"
        "border-radius: 12px;"
        "padding: 18px;"
        "font-size: 16px;"
        );

    mainLayout->addWidget(hostingLabel);

    // Participant count
    QHBoxLayout *resultsHeader =
        new QHBoxLayout();

    countLabel = new QLabel();

    countLabel->setStyleSheet(
        "font-size: 18px;"
        "font-weight: bold;"
        );

    resultsHeader->addWidget(countLabel);
    resultsHeader->addStretch();

    mainLayout->addLayout(resultsHeader);

    // Scrollable participant list
    QScrollArea *scrollArea =
        new QScrollArea();

    scrollArea->setWidgetResizable(true);

    QWidget *participantsWidget =
        new QWidget();

    participantsLayout =
        new QVBoxLayout(participantsWidget);

    participantsLayout->setContentsMargins(
        0, 0, 0, 0);

    participantsLayout->setSpacing(15);

    scrollArea->setWidget(participantsWidget);

    mainLayout->addWidget(scrollArea, 1);

    // Button connections
    connect(backButton,
            &QPushButton::clicked,
            this,
            &QWidget::close);

    // Load participants
    loadParticipants();
}

// Load students who joined the hosted break
void ParticipantsWindow::loadParticipants()
{
    // Remove previous results
    QLayoutItem *item;

    while ((item = participantsLayout->takeAt(0)))
    {
        if (item->widget())
        {
            item->widget()->hide();
            item->widget()->deleteLater();
        }

        delete item;
    }

    // Display an empty-state message
    auto showMessage = [this](QString message)
    {
        QLabel *messageLabel =
            new QLabel(message);

        messageLabel->setTextFormat(Qt::PlainText);
        messageLabel->setWordWrap(true);
        messageLabel->setAlignment(Qt::AlignCenter);

        messageLabel->setStyleSheet(
            "background-color: white;"
            "border-radius: 18px;"
            "padding: 35px;"
            "font-size: 16px;"
            "color: #78638D;"
            );

        participantsLayout->addWidget(messageLabel);
        participantsLayout->addStretch();
    };

    try
    {
        // Load student records
        StudentRecord record;

        vector<Student> students =
            record.readRecords();

        Student *host = nullptr;

        // Find current student
        for (Student &student : students)
        {
            if (student.getID() ==
                currentStudent.getID())
            {
                host = &student;
                break;
            }
        }

        if (host == nullptr)
        {
            throw std::runtime_error(
                "Student account could not be found."
                );
        }

        // Refresh current student
        currentStudent = *host;

        BreakSlot hostSlot =
            currentStudent.getAvailability();

        // Check whether student is hosting
        if (!hostSlot.isAvailable() ||
            !hostSlot.getIsHost())
        {
            hostingLabel->setText(
                "Your Hosted Break\n"
                "You are not currently hosting a break."
                );

            countLabel->setText("0 participants");

            showMessage(
                "You are not hosting a break.\n\n"
                "Go to Host a Break to publish "
                "a meeting spot for other students."
                );

            return;
        }

        // Display hosted break information
        hostingLabel->setText(
            "Your Hosted Break\n" +
            QString::fromStdString(
                hostSlot.getBuilding()) +
            " | " +
            formatTime(hostSlot.getStartTime()) +
            " - " +
            formatTime(hostSlot.getEndTime()) +
            "\nMeeting Spot: " +
            QString::fromStdString(
                hostSlot.getMeetingSpot())
            );

        // Find students who joined this host
        vector<const Student*> participants;

        for (const Student &student : students)
        {
            if (student.hasJoinedBreak() &&
                student.getJoinedHostID() ==
                    currentStudent.getID())
            {
                participants.push_back(&student);
            }
        }

        // Display participant count
        countLabel->setText(
            QString::number(
                static_cast<int>(participants.size())
                ) +
            (participants.size() == 1
                 ? " participant"
                 : " participants")
            );

        // No participants yet
        if (participants.empty())
        {
            showMessage(
                "No students have joined your break yet.\n\n"
                "Check again later."
                );

            return;
        }

        // Display each participant
        for (const Student *participant : participants)
        {
            BreakSlot participantSlot =
                participant->getAvailability();

            // Participant card
            QFrame *card = new QFrame();

            card->setObjectName("participantCard");

            QVBoxLayout *cardLayout =
                new QVBoxLayout(card);

            cardLayout->setContentsMargins(
                22, 20, 22, 20);

            cardLayout->setSpacing(12);

            // Participant name
            QLabel *nameLabel = new QLabel(
                formatName(
                    QString::fromStdString(
                        participant->getFullName())
                    )
                );

            nameLabel->setTextFormat(Qt::PlainText);

            nameLabel->setStyleSheet(
                "font-size: 22px;"
                "font-weight: bold;"
                );

            cardLayout->addWidget(nameLabel);

            // Participant major
            QString major =
                QString::fromStdString(
                    participant->getMajor());

            if (major.isEmpty())
            {
                major = "Major not specified";
            }

            QLabel *majorLabel =
                new QLabel(major);

            majorLabel->setTextFormat(Qt::PlainText);

            majorLabel->setStyleSheet(
                "font-size: 15px;"
                "color: #78638D;"
                );

            cardLayout->addWidget(majorLabel);

            // Participant availability
            QLabel *availabilityLabel =
                new QLabel(
                    "Availability: " +
                    formatTime(
                        participantSlot.getStartTime()) +
                    " - " +
                    formatTime(
                        participantSlot.getEndTime())
                    );

            cardLayout->addWidget(availabilityLabel);

            // Calculate overlapping time
            int overlapStart =
                std::max(
                    hostSlot.getStartTime(),
                    participantSlot.getStartTime()
                    );

            int overlapEnd =
                std::min(
                    hostSlot.getEndTime(),
                    participantSlot.getEndTime()
                    );

            QLabel *overlapLabel =
                new QLabel(
                    "Matching Time: " +
                    formatTime(overlapStart) +
                    " - " +
                    formatTime(overlapEnd)
                    );

            overlapLabel->setStyleSheet(
                "font-weight: bold;"
                "color: #7040A0;"
                );

            cardLayout->addWidget(overlapLabel);

            // Find shared interests
            QStringList sharedInterests;

            for (const string &interest1 :
                 currentStudent.getInterests())
            {
                for (const string &interest2 :
                     participant->getInterests())
                {
                    if (interest1 == interest2)
                    {
                        QString interest =
                            QString::fromStdString(
                                interest1);

                        if (!sharedInterests.contains(interest))
                        {
                            sharedInterests.append(interest);
                        }

                        break;
                    }
                }
            }

            QLabel *interestsLabel =
                new QLabel(
                    "Shared Interests: " +
                    (sharedInterests.isEmpty()
                         ? QString("None listed")
                         : sharedInterests.join(", "))
                    );

            interestsLabel->setTextFormat(Qt::PlainText);
            interestsLabel->setWordWrap(true);

            cardLayout->addWidget(interestsLabel);

            // Participant status
            QLabel *statusLabel =
                new QLabel("Status: Joined");

            statusLabel->setStyleSheet(
                "background-color: #E9DDF5;"
                "border-radius: 8px;"
                "padding: 10px;"
                "font-weight: bold;"
                );

            cardLayout->addWidget(statusLabel);

            participantsLayout->addWidget(card);
        }

        participantsLayout->addStretch();
    }
    catch (const std::exception &error)
    {
        hostingLabel->setText(
            "Unable to load hosted break."
            );

        countLabel->setText(
            "Unable to load participants"
            );

        showMessage(
            QString::fromStdString(error.what())
            );
    }
}
