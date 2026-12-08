#ifndef STUDENT_H
#define STUDENT_H

#include "User.h"
#include "BreakSlot.h"
#include <vector>

using namespace std;

class Student : public User
{
private:
    string major;
    vector<string> interests;
    BreakSlot availability;

    // Joined break information
    string joinedHostID;

public:
    // Constructor
    Student(string id, string firstName,
            string lastName, string email);

    // Getters
    string getMajor() const;
    vector<string> getInterests() const;
    BreakSlot getAvailability() const;

    // Update profile
    void setMajor(string major);
    void addInterest(string interest);
    void removeInterest(string interest);

    // Manage availability
    void setAvailability(BreakSlot slot);
    void clearAvailability();

    // Manage joined break
    string getJoinedHostID() const;
    bool hasJoinedBreak() const;
    void joinBreak(string hostID);
    void leaveBreak();

    // Display student profile
    void profile() const override;
};

#endif