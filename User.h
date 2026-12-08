#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>
using namespace std;

class User {
private:
    string studentID;
    string firstName;
    string lastName;
    string email;

public:
    User(string id, string firstName,
         string lastName, string email);

    string getID() const;
    string getFirstName() const;
    string getLastName() const;
    string getFullName() const;
    string getEmail() const;

  //	Allows the Student class to override profile().
    virtual void profile() const;
    virtual ~User() = default;
};

#endif