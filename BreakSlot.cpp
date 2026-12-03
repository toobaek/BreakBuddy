#include "BreakSlot.h"
#include <ctime>
#include <iomanip>
#include <stdexcept>

// Default constructor
BreakSlot::BreakSlot() {
    building = "";
    startTime = 0;
    endTime = 0;
    active = false;
    isHost = false;
    meetingSpot = "";
    note = "";
}

// Set break availability
void BreakSlot::setAvailability(string building, int start,
                                int end, bool host,
                                string spot, string note) {
    if (building.empty()) {
        throw invalid_argument("Enter a building.");
    }

    if (start < 0 || end > 1440 || start >= end) {
        throw invalid_argument("Invalid break time.");
    }

    if (host && spot.empty()) {
        throw invalid_argument("Enter a meeting spot.");
    }

    this->building = building;
    startTime = start;
    endTime = end;
    isHost = host;
    meetingSpot = spot;
    this->note = note;
    active = true;
}

// Getter functions
string BreakSlot::getBuilding() const {
    return building;
}

int BreakSlot::getStartTime() const {
    return startTime;
}

int BreakSlot::getEndTime() const {
    return endTime;
}

string BreakSlot::getMeetingSpot() const {
    return meetingSpot;
}

string BreakSlot::getNote() const {
    return note;
}

bool BreakSlot::getIsHost() const {
    return isHost;
}

// Check if availability is active
bool BreakSlot::isAvailable() const {
    time_t now = time(nullptr);
    tm* currentTime = localtime(&now);

    int currentMinutes = currentTime->tm_hour * 60
                         + currentTime->tm_min;

    return active && currentMinutes < endTime;
}

// Cancel availability
void BreakSlot::clearAvailability() {
    building = "";
    startTime = 0;
    endTime = 0;
    active = false;
    isHost = false;
    meetingSpot = "";
    note = "";
}

// Display availability
void BreakSlot::showAvailability() const {
    if (!isAvailable()) {
        cout << "No active availability." << endl;
        return;
    }

    cout << "Building: " << building << endl;

    cout << "Break Time: "
         << setfill('0')
         << setw(2) << startTime / 60 << ":"
         << setw(2) << startTime % 60 << " - "
         << setw(2) << endTime / 60 << ":"
         << setw(2) << endTime % 60 << endl;

    cout << setfill(' ');

    if (isHost) {
        cout << "Meeting Spot: " << meetingSpot << endl;

        if (!note.empty()) {
            cout << "Note: " << note << endl;
        }
    }
}