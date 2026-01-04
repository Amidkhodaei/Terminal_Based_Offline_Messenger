#include "Voice_Message.h"

//Voice_Message::Voice_Message(int sid): Messages(sid) {}

string Voice_Message::getType() const {
    return "VOICE";
}

void Voice_Message::display() const {
    cout << "[" << this->Send_Time << "] "
                  << "User " << this->Sender_id
                  << " sent a voice message ("
                  << this->duration << " sec)"
                  << endl;
}

string Voice_Message::serialize() const {
    return getType() + "|" +
               to_string(this->Sender_id) + "|" +
               this->Send_Time + "|" +
               to_string(this->duration);
}

void Voice_Message::Set_SendTime(const string& st) {
    this->Send_Time = st;
}

int Voice_Message::getSenderID() const {
    return this->Sender_id;
}

string Voice_Message::getcontent() const {
    string content;
    content = "Voice Message: (" + to_string(this->duration) + ")";
    return content;
}
