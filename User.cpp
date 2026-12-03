#include "User.h"

User::User(string id, string firstName,
           string lastName, string email) {
    studentID = id;
    this->firstName = firstName;
    this->lastName = lastName;
    this->email = email;
}

string User::getID() const {
    return studentID;
}

string User::getFirstName() const {
    return firstName;
}

string User::getLastName() const {
    return lastName;
}

string User::getFullName() const {
    return firstName + " " + lastName;
}

string User::getEmail() const {
    return email;
}

void User::profile() const {
    cout << "Name: " << getFullName() << endl;
    cout << "Student ID: " << studentID << endl;
    cout << "Email: " << email << endl;
}