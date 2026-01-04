#ifndef AUTHMANAGER_H
#define AUTHMANAGER_H
#include <vector>
#include "Private_Chat.h"
#include "User.h"

using namespace std;

class AuthManager {
public:
    static void Check_Uniqe_Username(vector<User>& users,const string& username);
    static void Check_Correct_Password(const string& password);
    static void Check_Same_Pass(const string& password, const string& password2);
    static void Chack_fullname(const string& fullname);
    static void Check_BirthDat(const int Y, const int M, const int D);
    static void Check_Year(const string& year);
    static void Check_Month(const string& month);
    static void Check_Day(const string& day);
    static User& Chack_Login(const string& username, const string& password, vector<User>& users);
    static void chech_number(const string& number);
    static void chech_Exist_Username(const vector<User>& users, const string& username);
    static void chech_Exist_chat(const vector<User>& users, const vector<Private_Chat*>& chats, const string& username);
};



#endif //AUTHMANAGER_H
