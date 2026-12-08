
#include "BreakSlot.h"
#include <ctime>
#include <iomanip>
#include <stdexcept>

// Default constructor
BreakSlot::BreakSlot()
{
    building = "";
    startTime = 0;
    endTime = 0;
    active = false;
    isHost = false;
    meetingSpot = "";
    note = "";
    date = "";
}

// Get today's date
string BreakSlot::getTodayDate()
{
    time_t now = time(nullptr);
    tm* currentTime = localtime(&now);

    char buffer[11];

    strftime(buffer, sizeof(buffer),
             "%Y-%m-%d", currentTime);

    return string(buffer);
}

// Set break availability
void BreakSlot::setAvailability(
    string building, int start,
    int end, bool host,
    string spot, string note,
    string date)
{
    // Only allow these three buildings
    if (building != "Main Campus" &&
        building != "Fiterman Hall" &&
        building != "Murray Building")
    {
        throw invalid_argument(
            "Please select a valid campus building.");
    }

    // Campus opening and closing hours
    const int openingTime = 6 * 60;
    const int closingTime = 23 * 60;

    // Validate campus hours
    if (start < openingTime || end > closingTime)
    {
        throw invalid_argument(
            "Breaks must be scheduled between "
            "6:00 AM and 11:00 PM.");
    }

    // Validate break duration
    if (start >= end)
    {
        throw invalid_argument(
            "End time must be after start time.");
    }

    // Validate hosting information
    if (host && spot.empty())
    {
        throw invalid_argument(
            "Enter a meeting spot.");
    }

    this->building = building;
    startTime = start;
    endTime = end;
    isHost = host;
    meetingSpot = spot;
    this->note = note;

    if (date.empty())
    {
        this->date = getTodayDate();
    }
    else
    {
        this->date = date;
    }

    active = true;
}

// Getter functions
string BreakSlot::getBuilding() const
{
    return building;
}

int BreakSlot::getStartTime() const
{
    return startTime;
}

int BreakSlot::getEndTime() const
{
    return endTime;
}

string BreakSlot::getMeetingSpot() const
{
    return meetingSpot;
}

string BreakSlot::getNote() const
{
    return note;
}

string BreakSlot::getDate() const
{
    return date;
}

bool BreakSlot::getIsHost() const
{
    return isHost;
}

// Check if availability has expired
bool BreakSlot::isAvailable() const
{
    if (!active || date != getTodayDate())
    {
        return false;
    }

    time_t now = time(nullptr);
    tm* currentTime = localtime(&now);

    int currentMinutes =
        currentTime->tm_hour * 60 +
        currentTime->tm_min;

    return currentMinutes < endTime;
}

// Cancel availability
void BreakSlot::clearAvailability()
{
    building = "";
    startTime = 0;
    endTime = 0;
    active = false;
    isHost = false;
    meetingSpot = "";
    note = "";
    date = "";
}

// Display availability
void BreakSlot::showAvailability() const
{
    if (!isAvailable())
    {
        cout << "No active availability." << endl;
        return;
    }

    cout << "Building: " << building << endl;
    cout << "Date: " << date << endl;

    cout << "Break Time: "
         << setfill('0')
         << setw(2) << startTime / 60 << ":"
         << setw(2) << startTime % 60 << " - "
         << setw(2) << endTime / 60 << ":"
         << setw(2) << endTime % 60 << endl;

    cout << setfill(' ');

    if (isHost)
    {
        cout << "Meeting Spot: "
             << meetingSpot << endl;

        if (!note.empty())
        {
            cout << "Note: " << note << endl;
        }
    }
}
