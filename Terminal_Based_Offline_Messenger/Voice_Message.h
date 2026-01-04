#ifndef VOICE_MESSAGE_H
#define VOICE_MESSAGE_H
#include "Messages.h"
#include <iostream>

using namespace std;

class Voice_Message : public Messages {
    int duration;

public:
    Voice_Message(int dur, int sid):Messages(sid), duration(dur) {};

    string getType() const override;
    void display() const override;
    void Set_SendTime(const string& st) override;
    string serialize() const override;
    int getSenderID() const override;
    string getcontent() const override;
};



#endif //VOICE_MESSAGE_H
