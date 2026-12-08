#ifndef MATCH_H
#define MATCH_H

#include "Student.h"

struct Match
{
    const Student* student;
    int score;
    vector<string> sharedInterests;
    int overlapStart;
    int overlapEnd;
};

#endif