
#include "availabilitywindow.h"
#include "StudentRecord.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QFrame>
#include <QMessageBox>
#include <QTime>
#include <QTimer>
#include <exception>
#include <stdexcept>

AvailabilityWindow::AvailabilityWindow(
    Student &student, QWidget *parent)
    : QWidget(parent),
    currentStudent(student)
{
    setWindowTitle("Break Buddy - My Availability");

    resize(900, 700);
    setMinimumSize(550, 550);

    // Purple theme
    setStyleSheet(R"(
        QWidget {
            background-color: #F5F0FA;
            color: #402060;
            font-family: Arial;
        }

        QLabel {
            background-color: transparent;
            font-size: 15px;
        }

        QFrame#availabilityCard {
            background-color: white;
            border-radius: 20px;
        }

        QComboBox, QTimeEdit {
            background-color: white;
            color: #402060;
            border: 1px solid #D3C9E3;
            border-radius: 10px;
            padding: 12px;
            font-size: 15px;
        }

        QComboBox QAbstractItemView {
            background-color: white;
            color: #402060;
            selection-background-color: #E9DDF5;
            selection-color: #402060;
        }

        QPushButton {
            background-color: #7040A0;
            color: white;
            border: none;
            border-radius: 10px;
            padding: 13px;
            font-size: 15px;
            font-weight: bold;
        }

        QPushButton:hover {
            background-color: #593080;
        }

        QPushButton#backButton,
        QPushButton#cancelButton {
            background-color: white;
            color: #7040A0;
            border: 1px solid #7040A0;
        }

        QPushButton#backButton:hover,
        QPushButton#cancelButton:hover {
            background-color: #E9DDF5;
        }

        QMessageBox QLabel {
            color: #402060;
        }
    )");

    // Main layout
    QVBoxLayout *mainLayout =
        new QVBoxLayout(this);

    mainLayout->setContentsMargins(30, 25, 30, 25);
    mainLayout->setSpacing(20);

    // Header
    QHBoxLayout *headerLayout =
        new QHBoxLayout();

    QLabel *title = new QLabel("Break Buddy");

    title->setStyleSheet(
        "font-size: 30px; font-weight: bold;");

    QPushButton *backButton =
        new QPushButton("Back to Dashboard");

    backButton->setObjectName("backButton");

    headerLayout->addWidget(title);
    headerLayout->addStretch();
    headerLayout->addWidget(backButton);

    mainLayout->addLayout(headerLayout);

    // Availability card
    QFrame *card = new QFrame();

    card->setObjectName("availabilityCard");
    card->setMaximumWidth(600);

    QVBoxLayout *cardLayout =
        new QVBoxLayout(card);

    cardLayout->setContentsMargins(30, 30, 30, 30);
    cardLayout->setSpacing(16);

    QLabel *heading =
        new QLabel("My Availability");

    heading->setStyleSheet(
        "font-size: 28px; font-weight: bold;");

    cardLayout->addWidget(heading);

    QLabel *subtitle = new QLabel(
        "Let other students know when you're free.");

    subtitle->setWordWrap(true);

    subtitle->setStyleSheet(
        "color: #78638D; font-size: 15px;");

    cardLayout->addWidget(subtitle);

    // Current availability status
    statusLabel = new QLabel();

    statusLabel->setWordWrap(true);

    cardLayout->addWidget(statusLabel);

    // Building selection
    QLabel *buildingLabel =
        new QLabel("Campus Building");

    buildingLabel->setStyleSheet(
        "font-weight: bold;");

    cardLayout->addWidget(buildingLabel);

    buildingInput = new QComboBox();

    buildingInput->addItem("Select a building");
    buildingInput->addItem("Main Campus");
    buildingInput->addItem("Fiterman Hall");
    buildingInput->addItem("Murray Building");

    buildingInput->setEditable(false);

    cardLayout->addWidget(buildingInput);

    // Campus opening hours
    QLabel *campusHoursLabel = new QLabel(
        "Campus hours: 6:00 AM - 11:00 PM");

    campusHoursLabel->setStyleSheet(
        "color: #78638D;"
        "font-size: 13px;");

    campusHoursLabel->setWordWrap(true);

    cardLayout->addWidget(campusHoursLabel);

    // Time selection layout
    QHBoxLayout *timeLayout =
        new QHBoxLayout();

    QVBoxLayout *startLayout =
        new QVBoxLayout();

    QVBoxLayout *endLayout =
        new QVBoxLayout();

    QLabel *startLabel =
        new QLabel("Start Time");

    QLabel *endLabel =
        new QLabel("End Time");

    startLabel->setStyleSheet(
        "font-weight: bold;");

    endLabel->setStyleSheet(
        "font-weight: bold;");

    startTimeInput = new QTimeEdit();
    endTimeInput = new QTimeEdit();

    startTimeInput->setDisplayFormat("hh:mm AP");
    endTimeInput->setDisplayFormat("hh:mm AP");

    // Restrict times to campus opening hours
    startTimeInput->setTimeRange(
        QTime(6, 0),
        QTime(22, 59));

    endTimeInput->setTimeRange(
        QTime(6, 1),
        QTime(23, 0));

    // Default break times
    startTimeInput->setTime(QTime(12, 0));
    endTimeInput->setTime(QTime(13, 0));

    startLayout->addWidget(startLabel);
    startLayout->addWidget(startTimeInput);

    endLayout->addWidget(endLabel);
    endLayout->addWidget(endTimeInput);

    timeLayout->addLayout(startLayout, 1);
    timeLayout->addLayout(endLayout, 1);

    cardLayout->addLayout(timeLayout);

    // Break duration
    durationLabel = new QLabel();

    durationLabel->setStyleSheet(
        "background-color: #F5F0FA;"
        "border-radius: 10px;"
        "padding: 12px;"
        "color: #402060;");

    cardLayout->addWidget(durationLabel);

    // Save availability button
    QPushButton *saveButton =
        new QPushButton("Save Availability");

    cardLayout->addWidget(saveButton);

    // Cancel availability button
    QPushButton *cancelButton =
        new QPushButton("Cancel Availability");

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

    // Connect time inputs
    connect(startTimeInput,
            &QTimeEdit::timeChanged,
            this,
            &AvailabilityWindow::updateDuration);

    connect(endTimeInput,
            &QTimeEdit::timeChanged,
            this,
            &AvailabilityWindow::updateDuration);

    // Connect buttons
    connect(saveButton,
            &QPushButton::clicked,
            this,
            &AvailabilityWindow::saveAvailability);

    connect(cancelButton,
            &QPushButton::clicked,
            this,
            &AvailabilityWindow::cancelAvailability);

    connect(backButton,
            &QPushButton::clicked,
            this,
            &QWidget::close);

    // Automatically update availability status
    QTimer *timer = new QTimer(this);

    connect(timer, &QTimer::timeout,
            this, &AvailabilityWindow::refreshStatus);

    timer->start(1000);

    // Load existing information
    loadAvailability();
    updateDuration();
    refreshStatus();
}

// Calculate break duration
void AvailabilityWindow::updateDuration()
{
    QTime start = startTimeInput->time();
    QTime end = endTimeInput->time();

    int minutes = start.secsTo(end) / 60;

    if (minutes <= 0)
    {
        durationLabel->setText(
            "Invalid break duration.");

        return;
    }

    int hours = minutes / 60;
    int remainingMinutes = minutes % 60;

    durationLabel->setText(
        QString("Break duration: %1 hr %2 min")
            .arg(hours)
            .arg(remainingMinutes));
}

// Load previously saved availability
void AvailabilityWindow::loadAvailability()
{
    BreakSlot slot =
        currentStudent.getAvailability();

    if (!slot.isAvailable())
    {
        return;
    }

    buildingInput->setCurrentText(
        QString::fromStdString(slot.getBuilding()));

    int start = slot.getStartTime();
    int end = slot.getEndTime();

    // Keep older saved times within the new input limits
    if (start < 360)
    {
        start = 360;
    }

    if (start > 1379)
    {
        start = 1379;
    }

    if (end < 361)
    {
        end = 361;
    }

    if (end > 1380)
    {
        end = 1380;
    }

    startTimeInput->setTime(
        QTime(start / 60, start % 60));

    endTimeInput->setTime(
        QTime(end / 60, end % 60));
}

// Display current availability
void AvailabilityWindow::refreshStatus()
{
    BreakSlot slot =
        currentStudent.getAvailability();

    if (!slot.isAvailable())
    {
        statusLabel->setText(
            "No active availability");

        statusLabel->setStyleSheet(
            "background-color: #F5F0FA;"
            "color: #78638D;"
            "border-radius: 10px;"
            "padding: 12px;");

        return;
    }

    int start = slot.getStartTime();
    int end = slot.getEndTime();

    QString startText =
        QTime(start / 60, start % 60)
            .toString("hh:mm AP");

    // Support older database records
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

    statusLabel->setText(
        "Availability saved\n" +
        QString::fromStdString(slot.getBuilding()) +
        "\n" + startText + " - " + endText);

    statusLabel->setStyleSheet(
        "background-color: #E9DDF5;"
        "color: #402060;"
        "border-radius: 10px;"
        "padding: 12px;");
}

// Save availability permanently
void AvailabilityWindow::persistAvailability(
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
        throw runtime_error(
            "Student account not found.");
    }

    vector<Student*> studentPointers;

    for (Student &student : students)
    {
        studentPointers.push_back(&student);
    }

    record.writeRecords(studentPointers);

    // Update dashboard student only after saving
    currentStudent.setAvailability(slot);

    refreshStatus();

    emit availabilityChanged();
}

// Save new or edited availability
void AvailabilityWindow::saveAvailability()
{
    if (buildingInput->currentIndex() == 0)
    {
        QMessageBox::warning(
            this, "Error",
            "Please select a campus building.");

        return;
    }

    QTime start = startTimeInput->time();
    QTime end = endTimeInput->time();

    int startMinutes =
        start.hour() * 60 + start.minute();

    int endMinutes =
        end.hour() * 60 + end.minute();

    // Campus opening and closing times
    const int openingTime = 6 * 60;
    const int closingTime = 23 * 60;

    // Validate campus hours
    if (startMinutes < openingTime ||
        endMinutes > closingTime)
    {
        QMessageBox::warning(
            this,
            "Invalid Campus Hours",
            "Breaks must be scheduled between "
            "6:00 AM and 11:00 PM.");

        return;
    }

    QTime now = QTime::currentTime();

    int currentMinutes =
        now.hour() * 60 + now.minute();

    // Validate break duration
    if (startMinutes >= endMinutes)
    {
        QMessageBox::warning(
            this, "Error",
            "End time must be after start time.");

        return;
    }

    // Prevent scheduling an expired break
    if (endMinutes <= currentMinutes)
    {
        QMessageBox::warning(
            this, "Error",
            "This break time has already passed.");

        return;
    }

    try
    {
        BreakSlot oldSlot =
            currentStudent.getAvailability();

        bool hosting =
            oldSlot.isAvailable() &&
            oldSlot.getIsHost();

        if (hosting)
        {
            auto answer = QMessageBox::question(
                this,
                "Update Hosted Break",
                "Changing availability will cancel "
                "your current hosted break. Continue?",
                QMessageBox::Yes | QMessageBox::No,
                QMessageBox::No);

            if (answer != QMessageBox::Yes)
            {
                return;
            }
        }

        BreakSlot slot;

        slot.setAvailability(
            buildingInput->currentText().toStdString(),
            startMinutes,
            endMinutes,
            false,
            "",
            ""
            );

        persistAvailability(slot);

        QMessageBox::information(
            this, "Success",
            "Availability saved successfully!");
    }
    catch (const std::exception &e)
    {
        QMessageBox::critical(
            this, "Error",
            QString::fromStdString(e.what()));
    }
}

// Cancel existing availability
void AvailabilityWindow::cancelAvailability()
{
    if (!currentStudent.getAvailability().isAvailable())
    {
        QMessageBox::information(
            this, "Availability",
            "You have no active availability.");

        return;
    }

    auto answer = QMessageBox::question(
        this,
        "Cancel Availability",
        "Are you sure you want to cancel "
        "your availability?",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);

    if (answer != QMessageBox::Yes)
    {
        return;
    }

    try
    {
        BreakSlot emptySlot;

        persistAvailability(emptySlot);

        buildingInput->setCurrentIndex(0);

        QMessageBox::information(
            this, "Success",
            "Availability cancelled successfully!");
    }
    catch (const std::exception &e)
    {
        QMessageBox::critical(
            this, "Error",
            QString::fromStdString(e.what()));
    }
}
