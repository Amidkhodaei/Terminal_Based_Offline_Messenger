#ifndef USER_H
#define USER_H
#include <string>
#include <chrono>
#include "iostream"
#include <fstream>

using namespace std;

class User {
    static int counter;
    int ID;
    string Username;
    string Fullname;
    string Birthday;
    string Joinday;
    string Password;

public:
    User(string username, string fullname, int Year, int Month, int Day, string password);
    string serialize();
    void SetBirthday(string birthday) {this->Birthday = birthday;}
    void SetJoinDay(string jday) {this->Joinday = jday;}
    int GetID() const {return ID;}
    string GetUsername() const {return Username;}
    string GetPassword() const {return Password;}
    string GetFullname() const {return Fullname;}
    string GetJoinday() const {return Joinday;}
    void ShowInformation();
    ~User();

};



#endif //USER_H
