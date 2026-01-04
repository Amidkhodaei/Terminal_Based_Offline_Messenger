#include "Text_Message.h"

/*Text_Message::Text_Message(string txt, int sid): Messages(sid) {
    this->text = txt;
}*/

string Text_Message::getType() const  {
    return "TEXT";
}


void Text_Message::display() const  {
    cout << "[" << this->Send_Time << "] "
              << "User " << this->Sender_id << ": "
              << this->text << endl;
}

string Text_Message::serialize() const  {
    return getType() + "|" +
           std::to_string(this->Sender_id) + "|" +
           this->Send_Time + "|" +
           text;
}

void Text_Message::Set_SendTime(const string& st) {
    this->Send_Time = st;
}

int Text_Message::getSenderID() const {
    return this->Sender_id;
}

string Text_Message::getcontent() const {
    return this->text;
}
