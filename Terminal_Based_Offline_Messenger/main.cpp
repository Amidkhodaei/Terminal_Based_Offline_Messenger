#include <bits/stdc++.h>

#include "ConsoleUI.h"
#include "FileManager.h"
#include "Private_Chat.h"
#include "Text_Message.h"
#include "User.h"
#include "Voice_Message.h"

using namespace std;

int main() {
    FileManager& fm = FileManager::getInstance();
    vector<User> users = fm.LoadUsers();
    vector<unique_ptr<Conversations>> allpvs;
    allpvs = fm.LoadPrivateChat();
    for (auto& user : allpvs) {
        user->LoadMessages(fm);
    }
    ConsoleUI ui = ConsoleUI();
    ui.run(users, allpvs);
    return 0;
}
