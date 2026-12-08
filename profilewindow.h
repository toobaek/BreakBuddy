#ifndef PROFILEWINDOW_H
#define PROFILEWINDOW_H

#include <QWidget>
#include <QLineEdit>
#include <QListWidget>
#include "Student.h"

class ProfileWindow : public QWidget
{
    Q_OBJECT

public:
    explicit ProfileWindow(Student &student,
                           QWidget *parent = nullptr);

private:
    Student &currentStudent;

    QLineEdit *majorInput;
    QLineEdit *interestInput;
    QListWidget *interestList;

private slots:
    void addInterest();
    void removeInterest();
    void saveProfile();
};

#endif
