#include "BreakBuddy.h"
#include <stdexcept>
#include <iomanip>

// Destructor
BreakBuddy::~BreakBuddy()
{
    for (Student* student : students)
    {
        delete student;
    }
}

// Register a new student
void BreakBuddy::registerStudent()
{
    string id, firstName, lastName, email;

    if (students.size() >= 100)
    {
        cout << "Maximum student limit reached." << endl;
        return;
    }

    cout << "\nCreate Account\n";

    // Validate first name
    do
    {
        cout << "First name: ";

        if (!getline(cin, firstName))
            return;

        if (firstName.empty())
        {
            cout << "First name cannot be empty." << endl;
        }

    } while (firstName.empty());

    // Validate last name
    do
    {
        cout << "Last name: ";

        if (!getline(cin, lastName))
            return;

        if (lastName.empty())
        {
            cout << "Last name cannot be empty." << endl;
        }

    } while (lastName.empty());

    // Validate email
    while (true)
    {
        cout << "Email: ";

        if (!getline(cin, email))
            return;

        if (email.find('@') == string::npos ||
            email.find('.') == string::npos)
        {
            cout << "Invalid email address. Try again." << endl;
        }
        else
        {
            break;
        }
    }

    // Validate student ID
    while (true)
    {
        cout << "Student ID: ";

        if (!getline(cin, id))
            return;

        if (id.length() != 8)
        {
            cout << "Student ID must contain 8 digits." << endl;
            continue;
        }

        bool validID = true;

        for (char digit : id)
        {
            if (digit < '0' || digit > '9')
            {
                validID = false;
                break;
            }
        }

        if (!validID)
        {
            cout << "Student ID must contain only numbers." << endl;
            continue;
        }

        bool accountExists = false;

        for (Student* student : students)
        {
            if (student->getID() == id)
            {
                accountExists = true;
                break;
            }
        }

        if (accountExists)
        {
            cout << "Account already exists. Enter another ID."
                 << endl;
            continue;
        }

        break;
    }

    Student* student = new Student(id, firstName,
                                   lastName, email);

    students.push_back(student);

    studentRecord.writeRecords(students);

    currentStudent = student;

    cout << "Account created successfully!" << endl;
}

// Login
void BreakBuddy::login()
{
    string id;

    cout << "\nEnter your student ID: ";

    if (!getline(cin, id))
        return;

    for (Student* student : students)
    {
        if (student->getID() == id)
        {
            currentStudent = student;

            cout << "Welcome, "
                 << student->getFirstName() << "!" << endl;

            return;
        }
    }

    cout << "Account not found." << endl;
}

// Logout
void BreakBuddy::logout()
{
    currentStudent = nullptr;

    cout << "Logged out successfully." << endl;
}

// Display profile and options
void BreakBuddy::showDashboard()
{
    string choice;

    while (currentStudent != nullptr)
    {
        cout << "\nMy Profile\n";

        currentStudent->profile();

        cout << "\n1. Update major";
        cout << "\n2. Add interest";
        cout << "\n3. Remove interest";
        cout << "\n4. Set or edit availability";
        cout << "\n5. Cancel availability";
        cout << "\n6. Find People";
        cout << "\n7. Logout";

        cout << "\nEnter your choice: ";

        if (!getline(cin, choice))
        {
            logout();
            return;
        }

        if (choice == "1")
        {
            string major;

            do
            {
                cout << "Enter your major: ";

                if (!getline(cin, major))
                    return;

                if (major.empty())
                {
                    cout << "Major cannot be empty." << endl;
                }

            } while (major.empty());

            currentStudent->setMajor(major);
            studentRecord.writeRecords(students);

            cout << "Major updated successfully!" << endl;
        }
        else if (choice == "2")
        {
            string interest;

            do
            {
                cout << "Enter your interest: ";

                if (!getline(cin, interest))
                    return;

                if (interest.empty())
                {
                    cout << "Interest cannot be empty." << endl;
                }

            } while (interest.empty());

            currentStudent->addInterest(interest);
            studentRecord.writeRecords(students);

            cout << "Interest added successfully!" << endl;
        }
        else if (choice == "3")
        {
            if (currentStudent->getInterests().empty())
            {
                cout << "You have no interests to remove." << endl;
            }
            else
            {
                string interest;

                cout << "Enter interest to remove: ";

                if (!getline(cin, interest))
                    return;

                currentStudent->removeInterest(interest);
                studentRecord.writeRecords(students);
            }
        }
        else if (choice == "4")
        {
            postAvailability();
        }
        else if (choice == "5")
        {
            cancelAvailability();
        }
        else if (choice == "6")
        {
            findBuddies();
        }
        else if (choice == "7")
        {
            logout();
        }
        else
        {
            cout << "Invalid choice." << endl;
        }
    }
}

// Set or edit availability
void BreakBuddy::postAvailability()
{
    string building;
    int startHour, startMinute;
    int endHour, endMinute;
    int startTime, endTime;
    char colon1, colon2;

    cout << "\nSet Availability\n";
    cout << "Use 24-hour time format." << endl;

    // Validate building
    do
    {
        cout << "Enter building: ";

        if (!getline(cin, building))
            return;

        if (building.empty())
        {
            cout << "Building cannot be empty." << endl;
        }

    } while (building.empty());

    // Validate start time
    while (true)
    {
        cout << "Start time (HH:MM): ";

        if (!(cin >> startHour >> colon1 >> startMinute))
        {
            if (cin.eof())
                return;

            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Invalid time. Try again." << endl;
            continue;
        }

        cin.ignore(10000, '\n');

        if (colon1 != ':' ||
            startHour < 0 || startHour > 23 ||
            startMinute < 0 || startMinute > 59)
        {
            cout << "Invalid start time." << endl;
            continue;
        }

        startTime = startHour * 60 + startMinute;

        break;
    }

    // Validate end time
    while (true)
    {
        cout << "End time (HH:MM): ";

        if (!(cin >> endHour >> colon2 >> endMinute))
        {
            if (cin.eof())
                return;

            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Invalid time. Try again." << endl;
            continue;
        }

        cin.ignore(10000, '\n');

        if (colon2 != ':' ||
            endHour < 0 || endHour > 23 ||
            endMinute < 0 || endMinute > 59)
        {
            cout << "Invalid end time." << endl;
            continue;
        }

        endTime = endHour * 60 + endMinute;

        if (endTime <= startTime)
        {
            cout << "End time must be after start time."
                 << endl;
            continue;
        }

        BreakSlot slot;

        try
        {
            slot.setAvailability(building, startTime,
                                 endTime, false, "", "");

            currentStudent->setAvailability(slot);

            cout << "Availability updated successfully!"
                 << endl;

            break;
        }
        catch (const exception& e)
        {
            cout << e.what() << endl;
        }
    }
}

// Cancel availability
void BreakBuddy::cancelAvailability()
{
    if (!currentStudent->getAvailability().isAvailable())
    {
        cout << "You have no active availability to cancel."
             << endl;
        return;
    }

    currentStudent->clearAvailability();

    cout << "Availability cancelled." << endl;
}

// Find matching hosts
void BreakBuddy::findBuddies()
{
    BreakSlot slot = currentStudent->getAvailability();

    if (!slot.isAvailable() || slot.getIsHost())
    {
        cout << "Set your availability to find people."
             << endl;

        postAvailability();

        slot = currentStudent->getAvailability();

        if (!slot.isAvailable() || slot.getIsHost())
        {
            return;
        }
    }

    vector<Match> matches =
        matcher.findMatches(*currentStudent, students);

    // No matching hosts
    if (matches.empty())
    {
        string choice;

        cout << "\nNo matching hosts found." << endl;

        while (true)
        {
            cout << "Would you like to become a host? (y/n): ";

            if (!getline(cin, choice))
                return;

            if (choice == "y" || choice == "Y" ||
                choice == "n" || choice == "N")
            {
                break;
            }

            cout << "Please enter y or n." << endl;
        }

        if (choice == "y" || choice == "Y")
        {
            string meetingSpot, note;

            do
            {
                cout << "Enter meeting spot: ";

                if (!getline(cin, meetingSpot))
                    return;

                if (meetingSpot.empty())
                {
                    cout << "Meeting spot cannot be empty."
                         << endl;
                }

            } while (meetingSpot.empty());

            cout << "Add a note (optional): ";

            if (!getline(cin, note))
                return;

            try
            {
                slot.setAvailability(
                    slot.getBuilding(),
                    slot.getStartTime(),
                    slot.getEndTime(),
                    true,
                    meetingSpot,
                    note
                );

                currentStudent->setAvailability(slot);

                cout << "Host availability published!"
                     << endl;
            }
            catch (const exception& e)
            {
                cout << e.what() << endl;
            }
        }

        return;
    }

    // Display matching hosts
    cout << "\nMatching Hosts\n";

    for (const Match& match : matches)
    {
        BreakSlot hostSlot =
            match.student->getAvailability();

        cout << "\nName: "
             << match.student->getFullName() << endl;

        cout << "Major: "
             << match.student->getMajor() << endl;

        cout << "Building: "
             << hostSlot.getBuilding() << endl;

        cout << "Meeting spot: "
             << hostSlot.getMeetingSpot() << endl;

        if (!hostSlot.getNote().empty())
        {
            cout << "Note: "
                 << hostSlot.getNote() << endl;
        }

        cout << "Shared interests: ";

        if (match.sharedInterests.empty())
        {
            cout << "None";
        }
        else
        {
            for (const string& interest :
                 match.sharedInterests)
            {
                cout << interest << " ";
            }
        }

        cout << endl;

        cout << "Overlapping time: "
             << setfill('0')
             << setw(2) << match.overlapStart / 60
             << ":"
             << setw(2) << match.overlapStart % 60
             << " - "
             << setw(2) << match.overlapEnd / 60
             << ":"
             << setw(2) << match.overlapEnd % 60
             << setfill(' ') << endl;

        cout << endl;
    }
}

// Run the application
void BreakBuddy::run()
{
    try
    {
        vector<Student> loadedStudents =
            studentRecord.readRecords();

        for (const Student& student : loadedStudents)
        {
            students.push_back(new Student(student));
        }

        string choice;

        while (true)
        {
            cout << "\nBreak Buddy\n";
            cout << "Bored during breaks? Not anymore.\n";

            cout << "\n1. Login";
            cout << "\n2. Create account";
            cout << "\n3. Exit";

            cout << "\nEnter your choice: ";

            if (!getline(cin, choice))
            {
                return;
            }

            if (choice == "1")
            {
                login();
            }
            else if (choice == "2")
            {
                registerStudent();
            }
            else if (choice == "3")
            {
                cout << "Goodbye!" << endl;
                return;
            }
            else
            {
                cout << "Invalid choice." << endl;
            }

            if (currentStudent != nullptr)
            {
                showDashboard();
            }
        }
    }
    catch (const exception& e)
    {
        cout << "Error: " << e.what() << endl;
    }
}

// Main function
int main()
{
    BreakBuddy app;

    app.run();

    return 0;
}
