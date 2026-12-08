#ifndef JOINEDBREAKWINDOW_H
#define JOINEDBREAKWINDOW_H

#include <QWidget>
#include "Student.h"

class QVBoxLayout;

class JoinedBreakWindow : public QWidget
{
    Q_OBJECT

public:
    explicit JoinedBreakWindow(
        Student &student,
        QWidget *parent = nullptr
        );

private:
    Student &currentStudent;
    QVBoxLayout *contentLayout;

private slots:
    void loadJoinedBreak();
    void leaveJoinedBreak();
};

#endif