#include "Private_Chat.h"
#include "FileManager.h"

Private_Chat::Private_Chat(int user1, int user2) : Conversations() {

    this->Participant.push_back(user1);
    this->Participant.push_back(user2);

    this->ConversationName = "Private_Chat";
}

string Private_Chat::getType() const {
    return "Private_Chat";
}

string Private_Chat::getConversationName(int conid, const vector<User>& users) const {
    for (int uid : Participant) {
        if (uid != conid) {
            auto it = std::find_if(users.begin(), users.end(),
                                   [&](const User& u){ return u.GetID() == uid; });
            if (it != users.end()) return it->GetUsername();
        }
    }
    return "unknown";
}

void Private_Chat::addMessage(unique_ptr<Messages> message) {
    FileManager::getInstance().saveMessages(this->ID, *message);
    this->messages.push_back(move(message));
}

void Private_Chat::displayMessages() const {
    for (auto& message : this->messages) {
        message->display();
    }
}

string Private_Chat::serialize() const {
    string result = to_string(this->ID) + "|" + this->getType() + "[";
    for (auto uid : this->Participant)
        result += to_string(uid) + ",";
    result += "]";
    return result;
}

void Private_Chat::LoadMessages(FileManager &fm) {
    auto loaded = fm.loadMessages(this->ID);
    for (auto& msg : loaded) {
        this->messages.push_back(move(msg));
    }
}
