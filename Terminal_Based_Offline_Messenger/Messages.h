#ifndef MESSAGES_H
#define MESSAGES_H
#include <string>
#include <chrono>

using namespace std;

class Messages {
protected:
    Messages(int sid);
    int Sender_id;
    string Send_Time;

public:
    virtual ~Messages();

    int getSenderId() const {
        return this->Sender_id;
    }

    string getTimestamp() const {
        return this->Send_Time;
    }
    virtual string getType() const = 0;
    virtual void display() const = 0;
    virtual string serialize() const = 0;
    virtual void Set_SendTime(const string& st);
    virtual int getSenderID() const = 0;
    virtual string getcontent() const = 0;
};



#endif //MESSAGES_H
