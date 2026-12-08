#ifndef BREAKBUDDY_H
#define BREAKBUDDY_H

#include "Student.h"
#include "StudentMatcher.h"
#include "StudentRecord.h"

using namespace std;

class BreakBuddy
{
private:
    vector<Student*> students;
    Student* currentStudent = nullptr;

    StudentMatcher matcher;
    StudentRecord studentRecord;

public:
    ~BreakBuddy();

    void registerStudent();
    void login();
    void logout();
    void showDashboard();
    void postAvailability();
    void cancelAvailability();
    void findBuddies();
    void run();
};

#endif