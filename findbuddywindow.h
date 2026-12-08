#ifndef FINDBUDDYWINDOW_H
#define FINDBUDDYWINDOW_H

#include <QWidget>
#include "Student.h"

class QLabel;
class QVBoxLayout;

class FindBuddyWindow : public QWidget
{
    Q_OBJECT

public:
    explicit FindBuddyWindow(
        Student &student,
        QWidget *parent = nullptr
        );

private:
    Student &currentStudent;

    QLabel *availabilityLabel;
    QLabel *resultsLabel;

    QVBoxLayout *resultsLayout;

    void joinHostedBreak(const string &hostID);

private slots:
    void loadMatches();
};

#endif