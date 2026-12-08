
#include "findbuddywindow.h"
#include "StudentMatcher.h"
#include "StudentRecord.h"

#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QScrollArea>
#include <QMessageBox>
#include <QStringList>
#include <QTime>
#include <QTimer>
#include <exception>
#include <stdexcept>
#include <algorithm>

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

// Format student names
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

FindBuddyWindow::FindBuddyWindow(
    Student &student,
    QWidget *parent)
    : QWidget(parent),
    currentStudent(student)
{
    setWindowTitle("Break Buddy - Find a Buddy");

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
            padding: 12px;
            font-size: 15px;
            font-weight: bold;
        }

        QPushButton:hover {
            background-color: #593080;
        }

        QPushButton:disabled {
            background-color: #D5C7E3;
            color: #FFFFFF;
        }

        QFrame#matchCard {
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
        new QLabel("Find a Buddy");

    titleLabel->setStyleSheet(
        "font-size: 30px;"
        "font-weight: bold;"
        );

    mainLayout->addWidget(titleLabel);

    // Page description
    QLabel *subtitleLabel = new QLabel(
        "Find students with matching breaks and interests."
        );

    subtitleLabel->setStyleSheet(
        "font-size: 16px;"
        "color: #78638D;"
        );

    subtitleLabel->setWordWrap(true);

    mainLayout->addWidget(subtitleLabel);

    // Current availability
    availabilityLabel = new QLabel();

    availabilityLabel->setWordWrap(true);

    availabilityLabel->setStyleSheet(
        "background-color: #E9DDF5;"
        "border-radius: 12px;"
        "padding: 18px;"
        "font-size: 16px;"
        );

    mainLayout->addWidget(availabilityLabel);

    // Results header
    QHBoxLayout *resultsHeader =
        new QHBoxLayout();

    resultsLabel = new QLabel();

    resultsLabel->setStyleSheet(
        "font-size: 18px;"
        "font-weight: bold;"
        );

    resultsHeader->addWidget(resultsLabel);
    resultsHeader->addStretch();

    mainLayout->addLayout(resultsHeader);

    // Scrollable results area
    QScrollArea *scrollArea =
        new QScrollArea();

    scrollArea->setWidgetResizable(true);

    QWidget *resultsWidget =
        new QWidget();

    resultsLayout =
        new QVBoxLayout(resultsWidget);

    resultsLayout->setContentsMargins(
        0, 0, 0, 0);

    resultsLayout->setSpacing(15);

    scrollArea->setWidget(resultsWidget);

    mainLayout->addWidget(scrollArea, 1);

    // Back button connection
    connect(backButton,
            &QPushButton::clicked,
            this,
            &QWidget::close);

    // Load matching students when page opens
    loadMatches();
}

// Load and display matching students
void FindBuddyWindow::loadMatches()
{
    // Remove previous results
    QLayoutItem *item;

    while ((item = resultsLayout->takeAt(0)))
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

        messageLabel->setTextFormat(
            Qt::PlainText);

        messageLabel->setAlignment(
            Qt::AlignCenter);

        messageLabel->setWordWrap(true);

        messageLabel->setStyleSheet(
            "background-color: white;"
            "border-radius: 18px;"
            "padding: 35px;"
            "font-size: 16px;"
            "color: #78638D;"
            );

        resultsLayout->addWidget(messageLabel);
        resultsLayout->addStretch();
    };

    try
    {
        // Load registered students
        StudentRecord record;

        vector<Student> students =
            record.readRecords();

        Student *savedStudent = nullptr;

        // Refresh logged-in student information
        for (Student &student : students)
        {
            if (student.getID() ==
                currentStudent.getID())
            {
                savedStudent = &student;
                break;
            }
        }

        if (savedStudent == nullptr)
        {
            throw std::runtime_error(
                "Student account could not be found."
                );
        }

        currentStudent = *savedStudent;

        BreakSlot currentSlot =
            currentStudent.getAvailability();

        // Check availability
        if (!currentSlot.isAvailable())
        {
            availabilityLabel->setText(
                "Your Availability\n"
                "No active break scheduled."
                );

            resultsLabel->setText(
                "Matching Students");

            showMessage(
                "Please set your availability in "
                "My Availability before finding a buddy."
                );

            return;
        }

        // Display current availability
        QString building =
            QString::fromStdString(
                currentSlot.getBuilding());

        availabilityLabel->setText(
            "Your Availability\n" +
            building + " | " +
            formatTime(currentSlot.getStartTime()) +
            " - " +
            formatTime(currentSlot.getEndTime())
            );

        // Hosts cannot join another break
        if (currentSlot.getIsHost())
        {
            resultsLabel->setText(
                "Matching Students");

            showMessage(
                "You are currently hosting a break. "
                "Cancel your hosted break before "
                "joining another student."
                );

            return;
        }

        // Prevent joining multiple breaks
        if (currentStudent.hasJoinedBreak())
        {
            resultsLabel->setText(
                "Break Already Joined");

            showMessage(
                "You have already joined a break.\n\n"
                "Go to My Joined Break to view "
                "your meeting details or leave the break."
                );

            return;
        }

        // Create student pointer vector
        vector<Student*> studentPointers;

        for (Student &student : students)
        {
            studentPointers.push_back(&student);
        }

        // Run matching algorithm
        StudentMatcher matcher;

        vector<Match> matches =
            matcher.findMatches(
                currentStudent,
                studentPointers
                );

        // Remove matches whose overlap has ended
        QTime now = QTime::currentTime();

        int currentMinutes =
            now.hour() * 60 + now.minute();

        matches.erase(
            std::remove_if(
                matches.begin(),
                matches.end(),
                [currentMinutes](const Match &match)
                {
                    return match.overlapEnd <=
                           currentMinutes;
                }
                ),
            matches.end()
            );

        // Display number of matches
        resultsLabel->setText(
            QString::number(
                static_cast<int>(matches.size())
                ) + " matching student" +
            (matches.size() == 1 ? "" : "s")
            );

        // No matching hosts
        if (matches.empty())
        {
            showMessage(
                "No matching students found.\n\n"
                "Try changing your availability "
                "or check again later."
                );

            return;
        }

        // Display matching students
        for (const Match &match : matches)
        {
            const Student *student =
                match.student;

            if (student == nullptr)
            {
                continue;
            }

            BreakSlot slot =
                student->getAvailability();

            // Create student card
            QFrame *card = new QFrame();

            card->setObjectName("matchCard");

            QVBoxLayout *cardLayout =
                new QVBoxLayout(card);

            cardLayout->setContentsMargins(
                22, 20, 22, 20);

            cardLayout->setSpacing(12);

            // Student name
            QLabel *nameLabel = new QLabel(
                formatName(
                    QString::fromStdString(
                        student->getFullName())
                    )
                );

            nameLabel->setTextFormat(
                Qt::PlainText);

            nameLabel->setStyleSheet(
                "font-size: 22px;"
                "font-weight: bold;"
                );

            cardLayout->addWidget(nameLabel);

            // Student major
            QString major =
                QString::fromStdString(
                    student->getMajor());

            if (major.isEmpty())
            {
                major = "Major not specified";
            }

            QLabel *majorLabel =
                new QLabel(major);

            majorLabel->setTextFormat(
                Qt::PlainText);

            majorLabel->setStyleSheet(
                "font-size: 15px;"
                "color: #78638D;"
                );

            cardLayout->addWidget(majorLabel);

            // Building
            QLabel *buildingLabel =
                new QLabel(
                    "Building: " +
                    QString::fromStdString(
                        slot.getBuilding())
                    );

            cardLayout->addWidget(buildingLabel);

            // Meeting spot
            QLabel *spotLabel =
                new QLabel(
                    "Meeting Spot: " +
                    QString::fromStdString(
                        slot.getMeetingSpot())
                    );

            spotLabel->setTextFormat(
                Qt::PlainText);

            spotLabel->setWordWrap(true);

            cardLayout->addWidget(spotLabel);

            // Hosted break time
            QLabel *timeLabel =
                new QLabel(
                    "Hosted Break: " +
                    formatTime(slot.getStartTime()) +
                    " - " +
                    formatTime(slot.getEndTime())
                    );

            cardLayout->addWidget(timeLabel);

            // Overlapping break time
            QLabel *overlapLabel =
                new QLabel(
                    "Matching Time: " +
                    formatTime(match.overlapStart) +
                    " - " +
                    formatTime(match.overlapEnd)
                    );

            overlapLabel->setStyleSheet(
                "font-weight: bold;"
                "color: #7040A0;"
                );

            cardLayout->addWidget(overlapLabel);

            // Shared interests
            QStringList sharedInterests;

            for (const string &interest :
                 match.sharedInterests)
            {
                sharedInterests.append(
                    QString::fromStdString(interest)
                    );
            }

            QLabel *interestsLabel =
                new QLabel(
                    "Shared Interests: " +
                    (sharedInterests.isEmpty()
                         ? QString("None listed")
                         : sharedInterests.join(", "))
                    );

            interestsLabel->setTextFormat(
                Qt::PlainText);

            interestsLabel->setWordWrap(true);

            cardLayout->addWidget(interestsLabel);

            // Optional host note
            if (!slot.getNote().empty())
            {
                QLabel *noteLabel =
                    new QLabel(
                        "Note: " +
                        QString::fromStdString(
                            slot.getNote())
                        );

                noteLabel->setTextFormat(
                    Qt::PlainText);

                noteLabel->setWordWrap(true);

                noteLabel->setStyleSheet(
                    "color: #78638D;"
                    "font-style: italic;"
                    );

                cardLayout->addWidget(noteLabel);
            }

            // Join button
            QPushButton *joinButton =
                new QPushButton("Join Break");

            // Store host ID safely
            string hostID = student->getID();

            // Connect Join Break button
            connect(joinButton,
                    &QPushButton::clicked,
                    this, [this, hostID]()
                    {
                        joinHostedBreak(hostID);
                    });

            cardLayout->addWidget(joinButton);

            resultsLayout->addWidget(card);
        }

        resultsLayout->addStretch();
    }
    catch (const std::exception &error)
    {
        resultsLabel->setText(
            "Unable to load matches");

        showMessage(
            QString::fromStdString(error.what())
            );
    }
}

// Join selected hosted break
void FindBuddyWindow::joinHostedBreak(
    const string &hostID)
{
    QMessageBox::StandardButton answer =
        QMessageBox::question(
            this,
            "Join Break",
            "Are you sure you want to join this break?",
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
        Student *host = nullptr;

        // Find participant and host
        for (Student &student : students)
        {
            if (student.getID() ==
                currentStudent.getID())
            {
                participant = &student;
            }

            if (student.getID() == hostID)
            {
                host = &student;
            }
        }

        // Validate both accounts
        if (participant == nullptr ||
            host == nullptr)
        {
            throw std::runtime_error(
                "Student account could not be found."
                );
        }

        // Prevent joining own break
        if (participant->getID() ==
            host->getID())
        {
            throw std::runtime_error(
                "You cannot join your own break."
                );
        }

        // Prevent multiple memberships
        if (participant->hasJoinedBreak())
        {
            throw std::runtime_error(
                "You have already joined a break."
                );
        }

        BreakSlot participantSlot =
            participant->getAvailability();

        BreakSlot hostSlot =
            host->getAvailability();

        // Validate participant availability
        if (!participantSlot.isAvailable())
        {
            throw std::runtime_error(
                "Please set your availability first."
                );
        }

        // Prevent hosting and joining simultaneously
        if (participantSlot.getIsHost())
        {
            throw std::runtime_error(
                "Cancel your hosted break before joining."
                );
        }

        // Validate hosted break
        if (!hostSlot.isAvailable() ||
            !hostSlot.getIsHost())
        {
            throw std::runtime_error(
                "This hosted break is no longer available."
                );
        }

        // Validate break date
        if (participantSlot.getDate() !=
            hostSlot.getDate())
        {
            throw std::runtime_error(
                "The break dates do not match."
                );
        }

        // Calculate overlapping time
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

        // Get current time
        QTime now = QTime::currentTime();

        int currentMinutes =
            now.hour() * 60 + now.minute();

        // Check whether overlap is valid
        if (overlapStart >= overlapEnd ||
            currentMinutes >= overlapEnd)
        {
            throw std::runtime_error(
                "Your break timings no longer overlap."
                );
        }

        // Join the hosted break
        participant->joinBreak(hostID);

        // Create student pointer vector
        vector<Student*> studentPointers;

        for (Student &student : students)
        {
            studentPointers.push_back(&student);
        }

        // Save membership
        record.writeRecords(studentPointers);

        // Verify saved membership
        vector<Student> savedStudents =
            record.readRecords();

        bool membershipSaved = false;

        for (const Student &student : savedStudents)
        {
            if (student.getID() ==
                currentStudent.getID())
            {
                currentStudent = student;

                membershipSaved =
                    student.getJoinedHostID() == hostID;

                break;
            }
        }

        if (!membershipSaved)
        {
            throw std::runtime_error(
                "The break is no longer available."
                );
        }

        // Success message
        QMessageBox::information(
            this,
            "Break Joined",
            "You have successfully joined the break!"
            );
    }
    catch (const std::exception &error)
    {
        QMessageBox::warning(
            this,
            "Unable to Join",
            QString::fromStdString(error.what())
            );
    }

    // Update results after joining
    QTimer::singleShot(
        0, this, &FindBuddyWindow::loadMatches);
}
