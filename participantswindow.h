#ifndef PARTICIPANTSWINDOW_H
#define PARTICIPANTSWINDOW_H

#include <QWidget>
#include "Student.h"

class QLabel;
class QVBoxLayout;

class ParticipantsWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ParticipantsWindow(
        Student &student,
        QWidget *parent = nullptr
        );

private:
    Student &currentStudent;

    QLabel *hostingLabel;
    QLabel *countLabel;

    QVBoxLayout *participantsLayout;

private slots:
    void loadParticipants();
};

#endif