#ifndef STUDENTRECORD_H
#define STUDENTRECORD_H

#include "Student.h"
#include <vector>
#include <string>

using namespace std;

class StudentRecord
{
public:
    void writeRecords(
        const vector<Student*>& students);

    vector<Student> readRecords();
};

#endif