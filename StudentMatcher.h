#ifndef STUDENTMATCHER_H
#define STUDENTMATCHER_H

#include "Student.h"
#include "Match.h"
#include <vector>

using namespace std;

class StudentMatcher
{
private:
    const int interestPoints = 5;
    const int majorPoints = 4;
    const int buildingPoints = 3;

    int matchScores[100][100];

    bool checkOverlap(const Student& student1,
                      const Student& student2);

    int calculateScore(const Student& student1,
                       const Student& student2);

public:
    vector<Match> findMatches(const Student& student,
                             const vector<Student*>& students);
};

#endif