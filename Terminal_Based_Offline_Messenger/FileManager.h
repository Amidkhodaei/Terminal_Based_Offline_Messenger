#ifndef FILEMANAGER_H
#define FILEMANAGER_H
#include <memory>

#include "Private_Chat.h"
#include "Text_Message.h"
#include "User.h"

using namespace std;

class FileManager {
    FileManager() = default;
    ~FileManager() = default;

    FileManager(const FileManager&) = delete;
    FileManager& operator=(const FileManager&) = delete;

public:
    static FileManager& getInstance();

    vector<User> LoadUsers();
    void SaveUsers(User& User);

    vector<unique_ptr<Conversations>> LoadPrivateChat();
    void SavePrivateChat(Private_Chat& pv);

    void saveMessages(int chatID, const Messages& messages);
    vector<unique_ptr<Messages>> loadMessages(int chatID);
};



#endif //FILEMANAGER_H
