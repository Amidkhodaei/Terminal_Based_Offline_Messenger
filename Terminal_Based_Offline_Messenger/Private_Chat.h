#ifndef PRIVATE_CHAT_H
#define PRIVATE_CHAT_H
#include "Conversations.h"
#include "Messages.h"
#include <vector>
#include "User.h"


using namespace std;

class Private_Chat : public Conversations {
    list <unique_ptr<Messages>> messages;

public:
    Private_Chat(int user1, int user2);

    void addMessage(unique_ptr<Messages> message) override;
    void displayMessages() const override;
    string getType() const override;
    string getConversationName(int conid, const vector<User>& users) const override;
    string serialize() const override;
    void LoadMessages(FileManager& fm) override;
    const list<unique_ptr<Messages>>& getmessages() {return this->messages;}
    int getID() const override {return ID;}

    //ios &(* getConversationName(int conid, const vector<User> & users))(ios &);
};



#endif //PRIVATE_CHAT_H
