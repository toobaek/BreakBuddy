#ifndef BREAKSLOT_H
#define BREAKSLOT_H

#include <iostream>
#include <string>
using namespace std;

class BreakSlot {
private:
    string building;
    int startTime;
    int endTime;
    bool active;
    bool isHost;
    string meetingSpot;
    string note;
    string date;

public:
    BreakSlot();

    void setAvailability(string building, int start,
                         int end, bool host,
                         string spot, string note,
                         string date = "");

    string getBuilding() const;
    int getStartTime() const;
    int getEndTime() const;
    string getMeetingSpot() const;
    string getNote() const;
    string getDate() const;

    bool getIsHost() const;
    bool isAvailable() const;

    static string getTodayDate();

    void clearAvailability();
    void showAvailability() const;
};

#endif