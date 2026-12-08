#include "Student.h"
#include <iostream>
#include <stdexcept>

// Constructor
Student::Student(string id, string firstName,
                 string lastName, string email)
    : User(id, firstName, lastName, email)
{
    major = "";
    joinedHostID = "";
}

// Getters
string Student::getMajor() const
{
    return major;
}

vector<string> Student::getInterests() const
{
    return interests;
}

BreakSlot Student::getAvailability() const
{
    return availability;
}

// Update major
void Student::setMajor(string major)
{
    this->major = major;
}

// Add an interest
void Student::addInterest(string interest)
{
    interests.push_back(interest);
}

// Remove an interest
void Student::removeInterest(string interest)
{
    for (size_t i = 0; i < interests.size(); i++)
    {
        if (interests[i] == interest)
        {
            interests.erase(interests.begin() + i);
            return;
        }
    }
}

// Set availability
void Student::setAvailability(BreakSlot slot)
{
    // Leave joined break if availability changes
    if (availability.getBuilding() != slot.getBuilding() ||
        availability.getStartTime() != slot.getStartTime() ||
        availability.getEndTime() != slot.getEndTime() ||
        availability.getDate() != slot.getDate() ||
        slot.getIsHost() ||
        !slot.isAvailable())
    {
        leaveBreak();
    }

    availability = slot;
}

// Clear availability
void Student::clearAvailability()
{
    availability.clearAvailability();

    leaveBreak();
}

// Return joined host ID
string Student::getJoinedHostID() const
{
    return joinedHostID;
}

// Check whether student has joined a break
bool Student::hasJoinedBreak() const
{
    return !joinedHostID.empty();
}

// Join a hosted break
void Student::joinBreak(string hostID)
{
    if (hostID.empty())
    {
        throw runtime_error(
            "Invalid host ID.");
    }

    if (hostID == getID())
    {
        throw runtime_error(
            "You cannot join your own break.");
    }

    if (!availability.isAvailable())
    {
        throw runtime_error(
            "Please set your availability first.");
    }

    if (availability.getIsHost())
    {
        throw runtime_error(
            "You cannot join while hosting a break.");
    }

    if (hasJoinedBreak())
    {
        throw runtime_error(
            "You have already joined a break.");
    }

    joinedHostID = hostID;
}

// Leave a joined break
void Student::leaveBreak()
{
    joinedHostID = "";
}

// Display student profile
void Student::profile() const
{
    User::profile();

    cout << "Major: " << major << endl;

    cout << "Interests: ";

    if (interests.empty())
    {
        cout << "No interests added";
    }
    else
    {
        for (const string &interest : interests)
        {
            cout << interest << " ";
        }
    }

    cout << endl;

    availability.showAvailability();

    if (hasJoinedBreak())
    {
        cout << "Joined host ID: "
             << joinedHostID << endl;
    }
}