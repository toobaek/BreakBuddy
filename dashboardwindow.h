#ifndef DASHBOARDWINDOW_H
#define DASHBOARDWINDOW_H

#include <QWidget>
#include "Student.h"

class DashboardWindow : public QWidget
{
    Q_OBJECT

public:
    explicit DashboardWindow(const Student &student,
                             QWidget *parent = nullptr);

private:
    Student currentStudent;
};

#endif