#include "Messages.h"

Messages::Messages(int sid) : Sender_id(sid) {
    auto now = chrono::system_clock::now();
    time_t now_time = chrono::system_clock::to_time_t(now);
    tm* localTime = localtime(&now_time);

    string st = to_string(localTime->tm_year + 1900) + '/'
                + to_string(localTime->tm_mon + 1) + '/'
                + to_string(localTime->tm_mday) + '_'
                + to_string(localTime->tm_hour) + ':'
                + to_string(localTime->tm_min) + ':'
                + to_string(localTime->tm_sec);
    this->Send_Time = st;
}

Messages::~Messages() {}

void Messages::Set_SendTime(const string& st) {
    this->Send_Time = st;
}