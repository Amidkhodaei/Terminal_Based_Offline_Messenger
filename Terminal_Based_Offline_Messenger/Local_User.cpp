#include "Local_User.h"

#include "Exceptions.h"
#include "FileManager.h"

string Local_User::toLower(string s)  {
    transform(s.begin(), s.end(), s.begin(),
              [](unsigned char c){ return tolower(c); });
    return s;
}


vector<User> Local_User::getAllUsers() {
    vector<User> result;

    copy_if(this->allusers.begin(),
            this->allusers.end(),
            back_inserter(result),
            [&](User &user)
            {return user.GetID() != this->localUser.GetID();});
    return result;
}

vector<User> Local_User::get_sorted_users(const int n) {
    vector<User> result = getAllUsers();
    if (n == 1) {
        sort(result.begin(),
             result.end(),
             [&](User &user1, User &user2){return toLower(user1.GetFullname()) < toLower(user2.GetFullname());});
    } else if (n == 2) {
        sort(result.begin(),
             result.end(),
             [](User &user1, User &user2){return user1.GetJoinday() < user2.GetJoinday();});
    } else if (n == 3) {
        sort(result.begin(), result.end(), [](User &user1, User &user2){return user1.GetID() < user2.GetID();});
    }
    return result;
}

vector<User> Local_User::get_Searched_users(const string value) {
    vector<User> us = getAllUsers();
    vector<User> result;
    string key = toLower(value);

    copy_if(us.begin(), us.end(),
            back_inserter(result),
            [&](const User& u) {
                return toLower(u.GetUsername()).find(key) != string::npos;
            });
    return result;
}

vector<Private_Chat*> Local_User::get_private_chats() {
    vector<Private_Chat*> result;

    for (auto& chat : allchats) {
        if (chat->getType() == "Private_Chat") {
            if (find(chat->getParticipant().begin(), chat->getParticipant().end(), localUser.GetID()) != chat->getParticipant().end()) {
                result.push_back(static_cast<Private_Chat*>(chat.get()));
            }
        }
    }

    return result;
}

vector<Private_Chat*> Local_User::get_private_chats(const string value) {
    vector<Private_Chat*> tmp = get_private_chats();

    vector<Private_Chat*> result;
    string key = toLower(value);

    copy_if(tmp.begin(), tmp.end(),
            back_inserter(result),
            [&](Private_Chat* chat) {
                string name =
                    chat->getConversationName(localUser.GetID(), allusers);
                return toLower(name).find(key) != string::npos;
            });
    return result;
}

vector<Private_Chat*> Local_User::get_Sorted_private_chats() {
    vector<Private_Chat*> result = get_private_chats();

    sort(result.begin(),
             result.end(),
             [&](Private_Chat* pv1, Private_Chat* pv2){return
                 toLower(pv1->getConversationName(this->localUser.GetID(), this->allusers))
                 < toLower(pv2->getConversationName(this->localUser.GetID(), this->allusers));});

    return result;
}

vector<pair<string, string>> Local_User::get_messages(const int n) {
    vector<pair<string, string>> result;
    vector<Private_Chat*> tmp = get_private_chats();

    const list<unique_ptr<Messages>>& mm = tmp[n-1]->getmessages();
    for (const auto& msg : mm) {
        int senderID = msg->getSenderID();

        auto it = find_if(allusers.begin(), allusers.end(),
                          [&](const User& u) {
                              return u.GetID() == senderID;
                          });

        string senderName = (it != allusers.end())
                            ? it->GetUsername()
                            : "Unknown";

        result.emplace_back(senderName, msg->getcontent());
    }

    return result;
}

int Local_User::get_chat_ID(int index) {
    auto privateChats = get_private_chats();

    return privateChats[index - 1]->getID();
}

void Local_User::add_messages(int chatID, unique_ptr<Messages> message) {
    for (auto& chat : allchats) {
        if (chat->getID() == chatID) {
            chat->addMessage(move(message));
            return;
        }
    }
    throw runtime_error("Chat not found");
}

int Local_User::get_ID_by_username(const string &username) {
    int id = -1;

    for (auto& user : allusers) {
        if (user.GetUsername() == username) id = user.GetID();
    }
    return id;
}

void Local_User::add_private_chat(const int userid1, const int userid2) {
    auto pv1 = make_unique<Private_Chat>(userid1, userid2);
    FileManager::getInstance().SavePrivateChat(*pv1);
    allchats.push_back(move(pv1));
}
