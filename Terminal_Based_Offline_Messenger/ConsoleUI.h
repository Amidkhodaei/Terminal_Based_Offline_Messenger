#ifndef CONSOLEUI_H
#define CONSOLEUI_H
#define F_BLACK     "\033[30m"
#define F_RED       "\033[31m"
#define F_GREEN     "\033[32m"
#define F_YELLOW    "\033[33m"
#define F_BLUE      "\033[34m"
#define F_MAGENTA   "\033[35m"
#define F_CYAN      "\033[36m"
#define F_WHITE     "\033[37m"
#define F_BRIGHT_BLACK   "\033[90m"
#define F_BRIGHT_RED     "\033[91m"
#define F_BRIGHT_GREEN   "\033[92m"
#define F_BRIGHT_YELLOW  "\033[93m"
#define F_BRIGHT_BLUE    "\033[94m"
#define F_BRIGHT_MAGENTA "\033[95m"
#define F_BRIGHT_CYAN    "\033[96m"
#define F_BRIGHT_WHITE   "\033[97m"
#define F_RESET       "\033[0m"
#include <iostream>
#include <vector>

#include "Conversations.h"
#include "Local_User.h"
#include "User.h"

using namespace std;

class ConsoleUI {
private:
    void ShowMainMenu(Local_User& localuser);
    void Login(vector<User>& users, vector<unique_ptr<Conversations>>& chats);
    void Signup(vector<User>& users);
    string getHiddenPassword();
public:
    void run(vector<User>& users, vector<unique_ptr<Conversations>>& chats);
};



#endif //CONSOLEUI_H
