#include "dashboardwindow.h"
#include "profilewindow.h"
#include "availabilitywindow.h"
#include "findbuddywindow.h"
#include "hostwindow.h"
#include "joinedbreakwindow.h"
#include "participantswindow.h"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QTimer>
#include <QTime>


DashboardWindow::DashboardWindow(const Student &student,
                                 QWidget *parent)
    : QWidget(parent),
    currentStudent(student)
{
    setWindowTitle("Break Buddy - Dashboard");

    resize(900, 700);
    setMinimumSize(700, 600);

    // Dashboard styling
    setStyleSheet(R"(
        QWidget {
            background-color: #F5F0FA;
            color: #402060;
            font-family: Arial;
        }

        QPushButton {
            background-color: #7040A0;
            color: white;
            border: none;
            border-radius: 12px;
            padding: 15px;
            font-size: 16px;
            font-weight: bold;
        }

        QPushButton:hover {
            background-color: #593080;
        }

        QFrame#dashboardCard {
            background-color: white;
            border-radius: 18px;
        }

        QFrame#dashboardCard QLabel {
            background-color: transparent;
        }
    )");

    // Main layout
    QVBoxLayout *mainLayout =
        new QVBoxLayout(this);

    mainLayout->setContentsMargins(35, 25, 35, 25);
    mainLayout->setSpacing(20);

    // Header
    QHBoxLayout *headerLayout =
        new QHBoxLayout();

    QLabel *titleLabel =
        new QLabel("Break Buddy");

    titleLabel->setStyleSheet(
        "font-size: 30px; font-weight: bold;"
        );

    QPushButton *logoutButton =
        new QPushButton("Logout");

    logoutButton->setFixedWidth(110);

    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(logoutButton);

    mainLayout->addLayout(headerLayout);

    // Format student's first name
    QString firstName =
        QString::fromStdString(
            currentStudent.getFirstName()
            ).toLower();

    if (!firstName.isEmpty())
    {
        firstName[0] = firstName.at(0).toUpper();
    }

    // Personalized welcome message
    QLabel *welcomeLabel = new QLabel(
        "Welcome, " + firstName + "!"
        );

    welcomeLabel->setStyleSheet(
        "font-size: 28px; font-weight: bold;"
        );

    mainLayout->addWidget(welcomeLabel);

    QLabel *subtitleLabel = new QLabel(
        "Make the most of your breaks."
        );

    subtitleLabel->setStyleSheet(
        "font-size: 16px; color: #78638D;"
        );

    mainLayout->addWidget(subtitleLabel);

    // Dashboard grid
    QGridLayout *gridLayout =
        new QGridLayout();

    gridLayout->setSpacing(18);

    gridLayout->setColumnStretch(0, 1);
    gridLayout->setColumnStretch(1, 1);

    gridLayout->setRowStretch(0, 1);
    gridLayout->setRowStretch(1, 1);
    gridLayout->setRowStretch(2, 1);

    // Function to create dashboard cards
    auto createCard = [&](QString title,
                          QString description,
                          QString buttonName,
                          int row, int column)
    {
        QFrame *card = new QFrame();

        card->setObjectName("dashboardCard");

        QVBoxLayout *cardLayout =
            new QVBoxLayout(card);

        cardLayout->setContentsMargins(
            20, 20, 20, 20);

        QLabel *heading = new QLabel(title);

        heading->setStyleSheet(
            "font-size: 20px; font-weight: bold;"
            );

        QLabel *details =
            new QLabel(description);

        details->setWordWrap(true);

        details->setStyleSheet(
            "font-size: 14px; color: #78638D;"
            );

        QPushButton *button =
            new QPushButton("Open");

        button->setObjectName(buttonName);

        cardLayout->addWidget(heading);
        cardLayout->addWidget(details);
        cardLayout->addStretch();
        cardLayout->addWidget(button);

        gridLayout->addWidget(card, row, column);
    };

    // Profile card
    createCard(
        "My Profile",
        "View and update your major and interests.",
        "profileButton", 0, 0
        );

    // Availability card
    createCard(
        "My Availability",
        "Set, edit or cancel your break time.",
        "availabilityButton", 0, 1
        );

    // Find a buddy card
    createCard(
        "Find a Buddy",
        "Find students with matching availability.",
        "findBuddyButton", 1, 0
        );

    // Host a break card
    createCard(
        "Host a Break",
        "Create a meeting spot for other students.",
        "hostButton", 1, 1
        );

    // Joined break card
    createCard(
        "My Joined Break",
        "View or leave your joined break.",
        "joinedBreakButton", 2, 0
        );

    // Participants card
    createCard(
        "My Participants",
        "See who has joined your hosted break.",
        "participantsButton", 2, 1
        );

    mainLayout->addLayout(gridLayout, 1);

    // Availability status
    QLabel *statusLabel = new QLabel();

    statusLabel->setWordWrap(true);

    statusLabel->setStyleSheet(
        "background-color: #E9DDF5;"
        "border-radius: 10px;"
        "padding: 15px;"
        "font-size: 15px;"
        );

    mainLayout->addWidget(statusLabel);

    // Function to update availability status
    auto refreshAvailability = [this, statusLabel]()
    {
        BreakSlot slot =
            currentStudent.getAvailability();

        // No availability or expired break
        if (!slot.isAvailable())
        {
            statusLabel->setText(
                "Current availability: "
                "No active break scheduled."
                );

            return;
        }

        // Get saved break timings
        int start = slot.getStartTime();
        int end = slot.getEndTime();

        QString startText =
            QTime(start / 60, start % 60)
                .toString("hh:mm AP");

        QString endText;

        if (end == 1440)
        {
            endText = "12:00 AM";
        }
        else
        {
            endText =
                QTime(end / 60, end % 60)
                    .toString("hh:mm AP");
        }

        // Get campus building
        QString building =
            QString::fromStdString(
                slot.getBuilding());

        // Check whether the break has started
        QTime now = QTime::currentTime();

        int currentMinutes =
            now.hour() * 60 + now.minute();

        QString status;

        if (currentMinutes < start)
        {
            status = "Upcoming break: ";
        }
        else
        {
            status = "Currently available: ";
        }

        // Display availability information
        QString message =
            status + building +
            " | " + startText +
            " - " + endText;

        // Display hosting status
        if (slot.getIsHost())
        {
            message += " | Hosting a break";
        }

        statusLabel->setText(message);
    };

    // Display saved availability immediately
    refreshAvailability();

    // Automatically refresh every second
    QTimer *availabilityTimer =
        new QTimer(this);

    connect(availabilityTimer,
            &QTimer::timeout,
            this,
            refreshAvailability);

    availabilityTimer->start(1000);

    // Open My Profile
    QPushButton *profileButton =
        findChild<QPushButton*>("profileButton");

    connect(profileButton,
            &QPushButton::clicked,
            this, [this]()
            {
                ProfileWindow *profile =
                    new ProfileWindow(currentStudent, this);

                profile->setWindowFlag(Qt::Window, true);

                profile->setAttribute(Qt::WA_DeleteOnClose);

                connect(profile,
                        &QObject::destroyed,
                        this, [this]()
                        {
                            this->show();
                        });

                profile->show();
                this->hide();
            });

    // Open My Availability
    QPushButton *availabilityButton =
        findChild<QPushButton*>("availabilityButton");

    connect(availabilityButton,
            &QPushButton::clicked,
            this, [this, refreshAvailability]()
            {
                AvailabilityWindow *availability =
                    new AvailabilityWindow(
                        currentStudent, this);

                availability->setWindowFlag(
                    Qt::Window, true);

                availability->setAttribute(
                    Qt::WA_DeleteOnClose);

                // Update dashboard when availability changes
                connect(availability,
                        &AvailabilityWindow::availabilityChanged,
                        this,
                        refreshAvailability);

                // Return to dashboard
                connect(availability,
                        &QObject::destroyed,
                        this, [this, refreshAvailability]()
                        {
                            refreshAvailability();
                            this->show();
                        });

                availability->show();
                this->hide();
            });
    // Open Find a Buddy
    QPushButton *findBuddyButton =
        findChild<QPushButton*>("findBuddyButton");

    connect(findBuddyButton,
            &QPushButton::clicked,
            this, [this]()
            {
                FindBuddyWindow *findBuddy =
                    new FindBuddyWindow(
                        currentStudent, this);

                findBuddy->setWindowFlag(
                    Qt::Window, true);

                findBuddy->setAttribute(
                    Qt::WA_DeleteOnClose);

                connect(findBuddy,
                        &QObject::destroyed,
                        this, [this]()
                        {
                            this->show();
                        });

                findBuddy->show();
                this->hide();
            });
    // Open Host a Break
    QPushButton *hostButton =
        findChild<QPushButton*>("hostButton");

    connect(hostButton,
            &QPushButton::clicked,
            this, [this, refreshAvailability]()
            {
                HostWindow *host =
                    new HostWindow(currentStudent, this);

                host->setWindowFlag(
                    Qt::Window, true);

                host->setAttribute(
                    Qt::WA_DeleteOnClose);

                connect(host,
                        &HostWindow::availabilityChanged,
                        this,
                        refreshAvailability);

                connect(host,
                        &QObject::destroyed,
                        this, [this, refreshAvailability]()
                        {
                            refreshAvailability();
                            this->show();
                        });

                host->show();
                this->hide();
            });
    // Open My Joined Break
    QPushButton *joinedBreakButton =
        findChild<QPushButton*>("joinedBreakButton");

    connect(joinedBreakButton,
            &QPushButton::clicked,
            this, [this]()
            {
                JoinedBreakWindow *joinedBreak =
                    new JoinedBreakWindow(
                        currentStudent, this);

                joinedBreak->setWindowFlag(
                    Qt::Window, true);

                joinedBreak->setAttribute(
                    Qt::WA_DeleteOnClose);

                connect(joinedBreak,
                        &QObject::destroyed,
                        this, [this]()
                        {
                            this->show();
                        });

                joinedBreak->show();
                this->hide();
            });
    // Open My Participants
    QPushButton *participantsButton =
        findChild<QPushButton*>("participantsButton");

    connect(participantsButton,
            &QPushButton::clicked,
            this, [this]()
            {
                ParticipantsWindow *participants =
                    new ParticipantsWindow(
                        currentStudent, this);

                participants->setWindowFlag(
                    Qt::Window, true);

                participants->setAttribute(
                    Qt::WA_DeleteOnClose);

                connect(participants,
                        &QObject::destroyed,
                        this, [this]()
                        {
                            this->show();
                        });

                participants->show();
                this->hide();
            });
    // Logout
    connect(logoutButton,
            &QPushButton::clicked,
            this,
            &QWidget::close);
}