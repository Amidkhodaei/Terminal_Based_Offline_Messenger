#include "FileManager.h"
#include "Voice_Message.h"

FileManager& FileManager::getInstance() {
    static FileManager instance;
    return instance;
}

vector<User> FileManager::LoadUsers() {
    ifstream inFile("User.txt");
    if (!inFile.is_open()) {
        throw runtime_error("Could not open user file for reading");
    }

    vector<User> users;
    string line;

    while (getline(inFile, line)) {
        if (line.empty())
            continue;

        stringstream ss(line);
        string token;

        int id;
        string username, fullname, birthday, joinday, password;

        getline(ss, token, '|');
        id = std::stoi(token);
        getline(ss, username, '|');
        getline(ss, fullname, '|');
        getline(ss, birthday, '|');
        getline(ss, joinday, '|');
        getline(ss, password, '|');
        User user(username, fullname, 1000, 10, 10, password);
        user.SetBirthday(birthday);
        user.SetJoinDay(joinday);
        users.push_back(user);
    }

    inFile.close();
    return users;
}

void FileManager::SaveUsers(User& user) {
    ofstream outFile("User.txt", ios::app);

    if (!outFile.is_open()) {
        throw runtime_error("Could not open user file for writing");
    }

    outFile << user.serialize() << endl;
    outFile.close();
}

void FileManager::SavePrivateChat(Private_Chat &pv) {
    ofstream outFile("PrivateChat.txt", ios::app);

    if (!outFile.is_open()) {
        throw runtime_error("Could not open private chat file for writing");
    }

    outFile << pv.serialize() << endl;
    outFile.close();
}

vector<unique_ptr<Conversations>> FileManager::LoadPrivateChat() {
    ifstream inFile("PrivateChat.txt");

    if (!inFile.is_open()) {
        throw runtime_error("Could not open private chat file for reading");
    }

    vector<unique_ptr<Conversations>> result;
    string line;

    while (getline(inFile, line)) {
        if (line.empty())
            continue;

        int pipePos = line.find('|');
        int chatId = stoi(line.substr(0, pipePos));
        string rest = line.substr(pipePos + 1);

        int bracketPos = rest.find('[');
        string type = rest.substr(0, bracketPos);

        int closeBracket = rest.find(']');
        string usersPart = rest.substr(bracketPos + 1,
                                       closeBracket - bracketPos - 1);

        stringstream ss(usersPart);
        string token;
        vector<int> users;

        while (getline(ss, token, ',')) {
            if (!token.empty())
                users.push_back(stoi(token));
        }

        if (users.size() == 2) {
            auto pv = make_unique<Private_Chat>(users[0], users[1]);
            result.push_back(move(pv));
        }
    }

    inFile.close();
    return result;
}

void FileManager::saveMessages(int chatID, const Messages& message) {
    ofstream out("Messages.txt", ios::app);
    if (!out.is_open())
        throw runtime_error("Cannot open Messages.txt");

    out << chatID << "|" << message.serialize() << endl;
    out.close();
}

vector<unique_ptr<Messages>> FileManager::loadMessages(int chatID) {
    ifstream inFile("Messages.txt");
    if (!inFile.is_open()) {
        throw runtime_error("Could not open messages file for reading");
    }

    vector<unique_ptr<Messages>> result;
    string line;

    while (getline(inFile, line)) {
        if (line.empty())
            continue;

        stringstream ss(line);
        string token;

        int fileChatID, senderID;
        string type, time, data;

        getline(ss, token, '|');
        fileChatID = stoi(token);

        if (fileChatID != chatID)
            continue;

        getline(ss, type, '|');
        getline(ss, token, '|');
        senderID = stoi(token);
        getline(ss, time, '|');
        getline(ss, data);

        if (type == "TEXT") {
            auto msg = make_unique<Text_Message>(data, senderID);
            msg->Set_SendTime(time);
            result.push_back(move(msg));
        }
        else if (type == "VOICE") {
            int duration = stoi(data);
            auto msg = make_unique<Voice_Message>(duration, senderID);
            msg->Set_SendTime(time);
            result.push_back(move(msg));
        }
    }
    inFile.close();
    return result;
}