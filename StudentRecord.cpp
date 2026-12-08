#include "StudentRecord.h"

#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QString>

#include <stdexcept>
#include <algorithm>
#include <ctime>
#include <map>

// Get the SQLite connection
static QSqlDatabase getDatabase()
{
    QSqlDatabase db = QSqlDatabase::database(
        "BreakBuddyConnection", false);

    if (!db.isValid() || !db.isOpen())
    {
        throw runtime_error(
            "Database connection is not available.");
    }

    return db;
}

// Execute a  SQL query
static void executeQuery(QSqlQuery &query)
{
    if (!query.exec())
    {
        throw runtime_error(
            query.lastError().text().toStdString());
    }
}

// Execute a direct SQL statement
static void executeSQL(
    QSqlDatabase &db,
    const QString &sql)
{
    QSqlQuery query(db);

    if (!query.exec(sql))
    {
        throw runtime_error(
            query.lastError().text().toStdString());
    }
}

// Check whether a joined break is still valid
static bool validMembership(
    const Student &student,
    const vector<Student*> &students)
{
    if (!student.hasJoinedBreak())
    {
        return false;
    }

    BreakSlot studentSlot =
        student.getAvailability();

    if (!studentSlot.isAvailable() ||
        studentSlot.getIsHost())
    {
        return false;
    }

    for (const Student *host : students)
    {
        if (host == nullptr)
        {
            continue;
        }

        if (host->getID() !=
            student.getJoinedHostID())
        {
            continue;
        }

        if (host->getID() == student.getID())
        {
            return false;
        }

        BreakSlot hostSlot =
            host->getAvailability();

        if (!hostSlot.isAvailable() ||
            !hostSlot.getIsHost())
        {
            return false;
        }

        if (studentSlot.getDate() !=
            hostSlot.getDate())
        {
            return false;
        }

        int overlapStart =
            std::max(
                studentSlot.getStartTime(),
                hostSlot.getStartTime());

        int overlapEnd =
            std::min(
                studentSlot.getEndTime(),
                hostSlot.getEndTime());

        time_t now = time(nullptr);
        tm *local = localtime(&now);

        if (local == nullptr)
        {
            return false;
        }

        int currentMinutes =
            local->tm_hour * 60 +
            local->tm_min;

        return overlapStart < overlapEnd &&
               currentMinutes < overlapEnd;
    }

    return false;
}

// Save student records into SQLite
void StudentRecord::writeRecords(
    const vector<Student*> &students)
{
    QSqlDatabase db = getDatabase();

    // Start a database transaction
    if (!db.transaction())
    {
        throw runtime_error(
            db.lastError().text().toStdString());
    }

    try
    {
        // Replace the existing student snapshot
        executeSQL(db, "DELETE FROM participants");
        executeSQL(db, "DELETE FROM interests");
        executeSQL(db, "DELETE FROM break_slots");
        executeSQL(db, "DELETE FROM students");

        map<string, qlonglong> breakIDs;

        // Save student accounts
        for (const Student *student : students)
        {
            if (student == nullptr)
            {
                continue;
            }

            QSqlQuery query(db);

            query.prepare(
                "INSERT INTO students "
                "(student_id, first_name, "
                "last_name, email, major) "
                "VALUES (?, ?, ?, ?, ?)");

            query.addBindValue(
                QString::fromStdString(
                    student->getID()));

            query.addBindValue(
                QString::fromStdString(
                    student->getFirstName()));

            query.addBindValue(
                QString::fromStdString(
                    student->getLastName()));

            query.addBindValue(
                QString::fromStdString(
                    student->getEmail()));

            query.addBindValue(
                QString::fromStdString(
                    student->getMajor()));

            executeQuery(query);
        }

        // Save interests and availability
        for (const Student *student : students)
        {
            if (student == nullptr)
            {
                continue;
            }

            // Save student interests
            for (const string &interest :
                 student->getInterests())
            {
                QSqlQuery query(db);

                query.prepare(
                    "INSERT INTO interests "
                    "(student_id, interest_name) "
                    "VALUES (?, ?)");

                query.addBindValue(
                    QString::fromStdString(
                        student->getID()));

                query.addBindValue(
                    QString::fromStdString(
                        interest));

                executeQuery(query);
            }

            // Save active break availability
            BreakSlot slot =
                student->getAvailability();

            if (!slot.isAvailable())
            {
                continue;
            }

            QSqlQuery query(db);

            query.prepare(
                "INSERT INTO break_slots "
                "(student_id, building, "
                "start_time, end_time, "
                "break_date, is_host, "
                "meeting_spot, note) "
                "VALUES (?, ?, ?, ?, ?, ?, ?, ?)");

            query.addBindValue(
                QString::fromStdString(
                    student->getID()));

            query.addBindValue(
                QString::fromStdString(
                    slot.getBuilding()));

            query.addBindValue(
                slot.getStartTime());

            query.addBindValue(
                slot.getEndTime());

            query.addBindValue(
                QString::fromStdString(
                    slot.getDate()));

            query.addBindValue(
                slot.getIsHost() ? 1 : 0);

            query.addBindValue(
                QString::fromStdString(
                    slot.getMeetingSpot()));

            query.addBindValue(
                QString::fromStdString(
                    slot.getNote()));

            executeQuery(query);

            breakIDs[student->getID()] =
                query.lastInsertId().toLongLong();
        }

        // Save joined break information
        for (const Student *student : students)
        {
            if (student == nullptr)
            {
                continue;
            }

            if (!validMembership(*student, students))
            {
                continue;
            }

            auto hostBreak =
                breakIDs.find(
                    student->getJoinedHostID());

            if (hostBreak == breakIDs.end())
            {
                continue;
            }

            QSqlQuery query(db);

            query.prepare(
                "INSERT INTO participants "
                "(participant_id, hosted_break_id) "
                "VALUES (?, ?)");

            query.addBindValue(
                QString::fromStdString(
                    student->getID()));

            query.addBindValue(
                hostBreak->second);

            executeQuery(query);
        }

        // Save all database changes
        if (!db.commit())
        {
            throw runtime_error(
                db.lastError().text().toStdString());
        }
    }
    catch (...)
    {
        // Undo changes if anything fails
        db.rollback();

        throw;
    }
}

// Read student records from SQLite
vector<Student> StudentRecord::readRecords()
{
    QSqlDatabase db = getDatabase();

    vector<Student> students;

    map<string, size_t> studentIndexes;

    // Load student accounts
    QSqlQuery studentQuery(db);

    studentQuery.prepare(
        "SELECT student_id, first_name, "
        "last_name, email, major "
        "FROM students ORDER BY student_id");

    executeQuery(studentQuery);

    while (studentQuery.next())
    {
        string id =
            studentQuery.value(0)
                .toString().toStdString();

        Student student(
            id,
            studentQuery.value(1)
                .toString().toStdString(),

            studentQuery.value(2)
                .toString().toStdString(),

            studentQuery.value(3)
                .toString().toStdString());

        student.setMajor(
            studentQuery.value(4)
                .toString().toStdString());

        studentIndexes[id] = students.size();

        students.push_back(student);
    }

    studentQuery.finish();

    // Load student interests
    QSqlQuery interestQuery(db);

    interestQuery.prepare(
        "SELECT student_id, interest_name "
        "FROM interests ORDER BY interest_id");

    executeQuery(interestQuery);

    while (interestQuery.next())
    {
        string id =
            interestQuery.value(0)
                .toString().toStdString();

        auto index =
            studentIndexes.find(id);

        if (index != studentIndexes.end())
        {
            students[index->second].addInterest(
                interestQuery.value(1)
                    .toString().toStdString());
        }
    }

    interestQuery.finish();

    // Load student availability
    QSqlQuery breakQuery(db);

    breakQuery.prepare(
        "SELECT student_id, building, "
        "start_time, end_time, "
        "break_date, is_host, "
        "meeting_spot, note "
        "FROM break_slots");

    executeQuery(breakQuery);

    while (breakQuery.next())
    {
        string id =
            breakQuery.value(0)
                .toString().toStdString();

        auto index =
            studentIndexes.find(id);

        if (index == studentIndexes.end())
        {
            continue;
        }

        BreakSlot slot;

        slot.setAvailability(
            breakQuery.value(1)
                .toString().toStdString(),

            breakQuery.value(2).toInt(),

            breakQuery.value(3).toInt(),

            breakQuery.value(5).toBool(),

            breakQuery.value(6)
                .toString().toStdString(),

            breakQuery.value(7)
                .toString().toStdString(),

            breakQuery.value(4)
                .toString().toStdString()
            );

        // Restore only unexpired breaks
        if (slot.isAvailable())
        {
            students[index->second]
                .setAvailability(slot);
        }
    }

    breakQuery.finish();

    // Load joined break information
    QSqlQuery participantQuery(db);

    participantQuery.prepare(
        "SELECT p.participant_id, b.student_id "
        "FROM participants p "
        "JOIN break_slots b "
        "ON p.hosted_break_id = b.break_id");

    executeQuery(participantQuery);

    while (participantQuery.next())
    {
        string participantID =
            participantQuery.value(0)
                .toString().toStdString();

        string hostID =
            participantQuery.value(1)
                .toString().toStdString();

        auto index =
            studentIndexes.find(participantID);

        if (index == studentIndexes.end())
        {
            continue;
        }

        Student &student =
            students[index->second];

        BreakSlot slot =
            student.getAvailability();

        if (!hostID.empty() &&
            hostID != participantID &&
            slot.isAvailable() &&
            !slot.getIsHost())
        {
            student.joinBreak(hostID);
        }
    }

    participantQuery.finish();

    // Create student pointer vector
    vector<Student*> studentPointers;

    for (Student &student : students)
    {
        studentPointers.push_back(&student);
    }

    // Remove expired or cancelled memberships
    for (Student &student : students)
    {
        if (student.hasJoinedBreak() &&
            !validMembership(
                student, studentPointers))
        {
            student.leaveBreak();
        }
    }

    return students;
}