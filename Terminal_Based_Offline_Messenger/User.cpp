#include "User.h"

int User::counter = 1;

User::User(string username, string fullname, int Year, int Month, int Day, string password)
    : Username(username), Fullname(fullname), Password(password) {
    string bday = to_string(Year) + '/' + to_string(Month) + '/' + to_string(Day);
    this->Birthday = bday;
    this->ID = counter;
    auto now = chrono::system_clock::now();
    time_t now_time = chrono::system_clock::to_time_t(now);
    tm* localTime = localtime(&now_time);

    string jd = to_string(localTime->tm_year + 1900) + '/'
                + to_string(localTime->tm_mon + 1) + '/'
                + to_string(localTime->tm_mday) + '_'
                + to_string(localTime->tm_hour) + ':'
                + to_string(localTime->tm_min) + ':'
                + to_string(localTime->tm_sec);
    this->Joinday = jd;
    counter++;
}

string User::serialize() {
    string result =  to_string(ID) + "|"
            + Username + "|"
            + Fullname + "|"
            + Birthday + "|"
            + Joinday + "|"
            + Password;

    return result;
}

void User::ShowInformation() {
    cout << this->ID << "|" << this->Username << " " << this->Fullname << " " << this->Birthday << "  " << this->Joinday << " " << this->Password << "\n";
}


User::~User() {
}
