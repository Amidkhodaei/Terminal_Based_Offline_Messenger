#ifndef CONVERSATIONS_H
#define CONVERSATIONS_H
#include <list>
#include <memory>
#include <string>

class FileManager;
#include "Messages.h"
#include "User.h"

using namespace std;

class Conversations {
    static int counter;

protected:
    int ID;
    list <int> Participant;
    string ConversationName;

public:
    Conversations();

    virtual int getID() const = 0;
    const list <int> &getParticipant() const {return this->Participant;};

    virtual string getType() const = 0;
    virtual string getConversationName(int conid, const vector<User>& users) const = 0;
    virtual string serialize() const = 0;
    virtual void LoadMessages(FileManager& fm) = 0;
    virtual void displayMessages() const = 0;
    virtual void addMessage(unique_ptr<Messages> message) = 0;
};



#endif //CONVERSATIONS_H
