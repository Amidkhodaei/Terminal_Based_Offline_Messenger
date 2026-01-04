#ifndef TEXT_MESSAGE_H
#define TEXT_MESSAGE_H
#include "Messages.h"
#include <iostream>

using namespace std;

class Text_Message : public Messages {
    string text;

public:
    Text_Message(string txt, int sid): text(txt), Messages(sid) {};

    string getType() const override;
    void display() const override;
    //void Set_SendTime(string& st) const override {this->Send_Time = st;}
    void Set_SendTime(const string& st) override;
    string serialize() const override;
    int getSenderID() const override;
    string getcontent() const override;
};



#endif //TEXT_MESSAGE_H
