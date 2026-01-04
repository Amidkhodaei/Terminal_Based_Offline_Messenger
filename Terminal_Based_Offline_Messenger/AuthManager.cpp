#include "AuthManager.h"

#include "Conversations.h"
#include "Exceptions.h"
#include "Private_Chat.h"

void AuthManager::Check_Uniqe_Username(vector<User>& users, const string& username) {
    auto it =
        find_if(users.begin(), users.end(), [&username](const User& user){return user.GetUsername() == username;});
    if (it != users.end()) {
        throw ExitUserNameException("This username is already taken!");
    }
}

void AuthManager::Check_Correct_Password(const string &password) {
    if (password.size() < 6)
        throw PasswordException("This Password is weak!");
}

void AuthManager::Check_Same_Pass(const string &password, const string &password2) {
    if (password != password2)
        throw PasswordException("There's different passwords!");
}

void AuthManager::Chack_fullname(const string &fullname) {
    if (fullname.empty())
        throw fullnameException("Your fullname is empty!");
}

void AuthManager::Check_BirthDat(const int Y, const int M, const int D) {
    if (Y < 1900 || Y >= 2025)
        throw InvalidBirthDateException("Your birth date (Year) is invalid!");
    if (M < 1 || M > 12)
        throw InvalidBirthDateException("Your birth date (Month) is invalid!");
    if (D < 1 || D > 31)
        throw InvalidBirthDateException("Your birth date (Day) is invalid!");
}

void AuthManager::Check_Year(const string &year) {
    if (year.size() != 4)
        throw InvalidBirthDateException("Year does not have correct format!");
    for (int i = 0 ; i < year.size(); i++) {
        if (year[i] < '0' || year[i] > '9')
            throw InvalidBirthDateException("Year does not have correct format!");
    }
}

void AuthManager::Check_Month(const string &month) {
    if (month.size() != 2 && month.size() != 1) {
        throw InvalidBirthDateException("Year does not have correct format!");
    }
    for (int i = 0 ; i < month.size(); i++) {
        if (month[i] < '0' || month[i] > '9')
            throw InvalidBirthDateException("Year does not have correct format!");
    }
}

void AuthManager::Check_Day(const string &day) {
    if (day.size() != 2 && day.size() != 1) {
        throw InvalidBirthDateException("Year does not have correct format!");
    }
    for (int i = 0 ; i < day.size(); i++) {
        if (day[i] < '0' || day[i] > '9')
            throw InvalidBirthDateException("Year does not have correct format!");
    }
}

User& AuthManager::Chack_Login(const string &username, const string &password, vector<User> &users) {
    auto it =
        find_if(users.begin(), users.end(), [&username](const User& user){return user.GetUsername() == username;});
    if (it == users.end()) {
        throw LoginFailedException("This username does not exist!");
    }

    if (it->GetPassword() != password) {
        throw LoginFailedException("This username does not have correct password!");
    }
    return *it;
}

void AuthManager::chech_number(const string &number) {
    for (int i = 0 ; i < number.size(); i++) {
        if (number[i] < '0' || number[i] > '9') {
            throw InvalidNumberException("This number is incorect!");
        }
    }
}

void AuthManager::chech_Exist_chat(const vector<User>& users, const vector<Private_Chat*>& chats ,const string &username) {

    int id = -1;
    for (const auto& u : users) {
        if (u.GetUsername() == username) id = u.GetID();
    }

    if (id == -1)
        throw ExitUserNameException("This username does not exist!");

    for (const auto& chat : chats) {
        auto participants = chat->getParticipant();
        for (int userID : participants) {
            if (userID == id) {
                throw PrivateChatAlreadyExistsException("This Chat Exist!");
            }
        }
    }
}