#include "StudentMatcher.h"
#include <algorithm>
#include <stdexcept>

// Check whether two students have overlapping breaks
bool StudentMatcher::checkOverlap(const Student& student1,
                                  const Student& student2)
{
    BreakSlot slot1 = student1.getAvailability();
    BreakSlot slot2 = student2.getAvailability();

    return slot1.getStartTime() < slot2.getEndTime() &&
           slot2.getStartTime() < slot1.getEndTime();
}

// Calculate compatibility score
int StudentMatcher::calculateScore(const Student& student1,
                                   const Student& student2)
{
    int score = 0;

    vector<string> interests1 = student1.getInterests();
    vector<string> interests2 = student2.getInterests();

    // Compare interests
    for (const string& interest1 : interests1)
    {
        for (const string& interest2 : interests2)
        {
            if (interest1 == interest2)
            {
                score += interestPoints;
                break;
            }
        }
    }

    // Compare majors
    if (!student1.getMajor().empty() &&
        student1.getMajor() == student2.getMajor())
    {
        score += majorPoints;
    }

    // Compare buildings
    if (student1.getAvailability().getBuilding() ==
        student2.getAvailability().getBuilding())
    {
        score += buildingPoints;
    }

    return score;
}

// Find matching students
vector<Match> StudentMatcher::findMatches(
    const Student& student,
    const vector<Student*>& students)
{
    vector<Match> matches;

    if (students.size() > 100)
    {
        throw runtime_error("Maximum student limit exceeded.");
    }

    BreakSlot currentSlot = student.getAvailability();

    if (!currentSlot.isAvailable() || currentSlot.getIsHost())
    {
        return matches;
    }

    // Find the current student's index
    int currentIndex = -1;

    for (int i = 0; i < students.size(); i++)
    {
        if (students[i] != nullptr &&
            students[i]->getID() == student.getID())
        {
            currentIndex = i;
            break;
        }
    }

    if (currentIndex == -1)
    {
        return matches;
    }

    // Initialize the current student's scores
    for (int j = 0; j < 100; j++)
    {
        matchScores[currentIndex][j] = -1;
    }

    // Compare the current student with other students
    for (int j = 0; j < students.size(); j++)
    {
        Student* other = students[j];

        if (other == nullptr || j == currentIndex)
        {
            continue;
        }

        BreakSlot otherSlot = other->getAvailability();

        if (!otherSlot.isAvailable() ||
            !otherSlot.getIsHost())
        {
            continue;
        }

        if (!checkOverlap(student, *other))
        {
            continue;
        }

        // Store compatibility score in the 2D array
        matchScores[currentIndex][j] =
            calculateScore(student, *other);

        Match match;

        match.student = other;
        match.score = matchScores[currentIndex][j];

        // Find overlapping time
        match.overlapStart = max(currentSlot.getStartTime(),
                                 otherSlot.getStartTime());

        match.overlapEnd = min(currentSlot.getEndTime(),
                               otherSlot.getEndTime());

        // Find shared interests
        for (const string& interest1 : student.getInterests())
        {
            for (const string& interest2 : other->getInterests())
            {
                if (interest1 == interest2)
                {
                    match.sharedInterests.push_back(interest1);
                    break;
                }
            }
        }

        matches.push_back(match);
    }

    // Sort matches from highest to lowest score
    sort(matches.begin(), matches.end(),
         [](const Match& a, const Match& b)
         {
             if (a.score == b.score)
             {
                 return (a.overlapEnd - a.overlapStart) >
                        (b.overlapEnd - b.overlapStart);
             }

             return a.score > b.score;
         });

    return matches;
}