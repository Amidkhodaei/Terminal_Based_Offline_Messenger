#ifndef LOCAL_USER_H
#define LOCAL_USER_H
#include "Conversations.h"
#include "Private_Chat.h"
#include "User.h"

using namespace std;

class Local_User {
    User& localUser;
    vector<User>& allusers;
    vector<unique_ptr<Conversations>>& allchats;
    string toLower(string s);

public:
    Local_User(User& user, vector<User>& users, vector<unique_ptr<Conversations>>& chats)
    : localUser(user), allusers(users), allchats(chats) {};

    int GetID() {return localUser.GetID();};
    string GetUsername() {return localUser.GetUsername();};

    vector<User> getAllUsers();
    vector<User> get_sorted_users(const int n);
    vector<User> get_Searched_users(const string value);

    vector<Private_Chat*> get_private_chats();
    vector<Private_Chat*> get_private_chats(const string value);
    vector<Private_Chat*> get_Sorted_private_chats();

    vector<pair<string,string>> get_messages(const int n);

    int get_chat_ID(int id);
    void add_messages(const int chid, unique_ptr<Messages> message);

    int get_ID_by_username(const string& username);
    void add_private_chat(const int userid1, const int userid2);
};



#endif //LOCAL_USER_H
