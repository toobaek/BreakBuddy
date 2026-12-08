#ifndef HOSTWINDOW_H
#define HOSTWINDOW_H

#include <QWidget>
#include "Student.h"

class QLabel;
class QLineEdit;
class QTextEdit;
class QPushButton;

class HostWindow : public QWidget
{
    Q_OBJECT

public:
    explicit HostWindow(
        Student &student,
        QWidget *parent = nullptr
        );

private:
    Student &currentStudent;

    QLabel *availabilityLabel;
    QLabel *statusLabel;

    QLineEdit *meetingSpotInput;
    QTextEdit *noteInput;

    QPushButton *publishButton;
    QPushButton *cancelButton;

    void refreshStatus();
    void loadHostedBreak();
    void persistAvailability(const BreakSlot &slot);

private slots:
    void publishBreak();
    void cancelHostedBreak();

signals:
    void availabilityChanged();
};

#endif