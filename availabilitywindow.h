#ifndef AVAILABILITYWINDOW_H
#define AVAILABILITYWINDOW_H

#include <QWidget>
#include <QComboBox>
#include <QTimeEdit>
#include <QLabel>
#include "Student.h"

class AvailabilityWindow : public QWidget
{
    Q_OBJECT

public:
    explicit AvailabilityWindow(
        Student &student,
        QWidget *parent = nullptr);

private:
    Student &currentStudent;

    QComboBox *buildingInput;
    QTimeEdit *startTimeInput;
    QTimeEdit *endTimeInput;

    QLabel *statusLabel;
    QLabel *durationLabel;

    void refreshStatus();
    void loadAvailability();
    void persistAvailability(const BreakSlot &slot);

private slots:
    void updateDuration();
    void saveAvailability();
    void cancelAvailability();

signals:
    void availabilityChanged();
};

#endif