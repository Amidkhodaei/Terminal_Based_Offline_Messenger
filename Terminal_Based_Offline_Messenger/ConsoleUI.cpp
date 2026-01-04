#include "ConsoleUI.h"
#include <conio.h>
#include "AuthManager.h"
#include "Exceptions.h"
#include "FileManager.h"
#include "Local_User.h"
#include "Voice_Message.h"

void ConsoleUI::run(vector<User>& users, vector<unique_ptr<Conversations>>& chats) {
    while(true) {
        cout << F_RED << "choose on of this option ans press Enter: \n";
        cout << F_BLUE << "1_ Sign Up\n";
        cout << F_BLUE << "2_ Login\n";
        cout << F_BLUE << "3_ Exit\n";
        cout << F_RESET;

        string choice;
        getline(cin, choice);
        if (choice == "1") {
            system("cls");
            ConsoleUI::Signup(users);
        } else if(choice == "2") {
            system("cls");
            ConsoleUI::Login(users, chats);
        } else if(choice == "3") {
            break;
        } else {
            cout << F_RED << "Wrong choice\n";
        }
    }
    system("pause");
    system("cls");
}

string ConsoleUI::getHiddenPassword() {
    string password;
    char ch;
    while (true) {
        ch = _getch();
        if (ch == '\r') {
            cout << endl;
            break;
        }
        else if (ch == '\b') {
            if (!password.empty()) {
                password.pop_back();
                cout << "\b \b";
            }
        }
        else {
            password.push_back(ch);
            cout << '*';
        }
    }
    return password;
}

void ConsoleUI::Signup(vector<User>& users) {
    cout << F_MAGENTA << "Please enter your username\n" << F_RESET;
    string username;
    getline(cin, username);
    cout << endl;
    try {
        AuthManager::Check_Uniqe_Username(users, username);
        cout << F_MAGENTA << "please enter your fullname\n" << F_RESET;
        string fullname;
        getline(cin, fullname);
        cout << endl;
        AuthManager::Chack_fullname(fullname);

        cout << F_MAGENTA << "please enter your BirhDay:\n" << F_RESET;
        cout << F_MAGENTA << "Year(1946): " << F_RESET;
        string input;
        int year;
        getline(cin, input);
        AuthManager::Check_Year(input);
        year = stoi(input);
        cout << F_MAGENTA << "Month(10): " << F_RESET;
        int month;
        getline(cin, input);
        AuthManager::Check_Month(input);
        month = stoi(input);
        cout << F_MAGENTA << "Day(2): " << F_RESET;
        int day;
        getline(cin, input);
        AuthManager::Check_Day(input);
        day = stoi(input);
        cout << endl;
        AuthManager::Check_BirthDat(year, month, day);

        cout << F_MAGENTA << "Please enter your password\n" << F_RESET;
        string password;
        password = getHiddenPassword();
        cout << endl;
        AuthManager::Check_Correct_Password(password);

        cout << F_MAGENTA << "Please enter your password again\n" << F_RESET;
        string pass;
        pass = getHiddenPassword();
        cout << endl;
        AuthManager::Check_Same_Pass(password, pass);

        User user(username, fullname, year, month, day, pass);
        FileManager::getInstance().SaveUsers(user);
        users.push_back(user);
        cout << F_GREEN << "Your account created!\n" << F_RESET;
    } catch(const ExitUserNameException& e) {
        cout << F_RED << e.what() << F_RESET << endl;
    } catch(const PasswordException& e) {
        cout << F_RED << e.what() << F_RESET << endl;
    } catch(const fullnameException& e) {
        cout << F_RED << e.what() << F_RESET << endl;
    } catch(const InvalidBirthDateException& e) {
        cout << F_RED << e.what() << F_RESET << endl;
    }
    system("pause");
    system("cls");
}

void ConsoleUI::Login(vector<User>& users, vector<unique_ptr<Conversations>>& chats) {
    bool chk = 1;
    while(chk) {
        cout << F_MAGENTA << "Please enter your username\n" << F_RESET;
        string username;
        getline(cin, username);
        cout << endl;

        cout << F_MAGENTA << "Please enter your password\n" << F_RESET;
        string password;
        password = getHiddenPassword();
        cout << endl;

        try {
            auto us = AuthManager::Chack_Login(username, password, users);
            chk = 0;

            cout << F_GREEN << "You have successfully logged in." << F_RESET << endl;
            system("pause");
            system("cls");
            Local_User lu(us, users, chats);
            ShowMainMenu(lu);
        } catch (const LoginFailedException& e) {
            cout << F_RED << e.what() << F_RESET << endl;
            system("pause");
            system("cls");
        }
    }
}

void ConsoleUI::ShowMainMenu(Local_User& localuser) {
    while(true) {
        cout << F_MAGENTA << "Choose one of this options and press Enter\n" << F_RESET;
        cout << F_GREEN << "Main Menu:" << endl;
        cout << F_BLUE << "1. View user list\n";
        cout << "2. View user conversations\n";
        cout << "3. Create new private conversation\n";
        cout << "4. Log out\n" << F_RESET;
        string input;
        getline(cin, input);
        if (input == "1") {
            system("cls");
            cout << F_MAGENTA << "Choose one of this options and press Enter\n" << F_RESET;
            cout << F_BLUE << "1. Show full list of users\n";
            cout << "2. Search by username\n";
            cout << "3. Sort users by ....\n" << F_RESET;
            getline(cin, input);
            if (input == "1") {
                system("cls");
                cout << F_YELLOW;
                vector<User> users = localuser.getAllUsers();
                for (int i = 0 ; i < users.size(); i++) {
                    cout << i+1 << "_ " << users[i].GetUsername() << endl;
                }
                if (users.size() == 0) {
                    cout << F_RED << "No users found!" << F_RESET << endl;
                }
                cout << F_RESET;
            } else if(input == "2") {
                system("cls");
                cout << F_MAGENTA << "Please enter your Key to Search:\n" << F_RESET;
                getline(cin, input);
                vector<User> users = localuser.get_Searched_users(input);
                for (int i = 0 ; i < users.size(); i++) {
                    cout << i+1 << "_ " << users[i].GetUsername() << endl;
                }
                if (users.size() == 0) {
                    cout << F_RED << "No users found!" << F_RESET << endl;
                }
            } else if(input == "3") {
                system("cls");
                cout << F_MAGENTA << "Sort users by :\n";
                cout << F_BLUE << "1. FullName\n";
                cout << "2. JoinDay\n";
                cout << "3. ID\n" << F_RESET;
                getline(cin, input);
                system("cls");
                if (input != "1" && input != "2" && input != "3") {
                    cout << F_RED << "Please enter a valid option\n" << F_RESET;
                } else {
                    vector<User> users = localuser.get_sorted_users(stoi(input));
                    for (int i = 0 ; i < users.size(); i++) {
                        cout << i+1 << "_ " << users[i].GetUsername() << " | " << users[i].GetFullname() << endl;
                    }
                    if (users.size() == 0) {
                        cout << F_RED << "No users found!" << F_RESET << endl;
                    }
                }
            } else {
                cout << F_RED << "Please enter a valid option\n" << F_RESET;
            }
        } else if (input == "2") {
            auto chats = localuser.get_private_chats();
            system("cls");
            cout << F_YELLOW;
            for (int i = 0 ; i < chats.size(); i++) {
                cout << i+1 << "_ " << chats[i]->getConversationName(localuser.GetID(),
                    localuser.getAllUsers()) << endl;
            }
            cout << F_RESET;

            cout << F_MAGENTA << "Choose one of this options and press Enter\n" << F_RESET;
            cout << F_BLUE << "1. Search by username on private_chat\n";
            cout << "2. Sort by username\n";
            cout << "3. See and send messages\n" << F_RESET;
            getline(cin, input);
            if (input != "1" && input != "2" && input != "3") {
                cout << F_RED << "Please enter a valid option\n" << F_RESET;
            }

            if (input == "1") {
                system("cls");
                cout << F_MAGENTA << "Please enter your Key to Search:\n" << F_RESET;
                getline(cin, input);
                vector<Private_Chat*> Searchedchat = localuser.get_private_chats(input);
                cout << F_YELLOW;
                for (int i = 0 ; i < Searchedchat.size(); i++) {
                    cout << i+1 << "_ " << Searchedchat[i]->getConversationName(localuser.GetID(),
                        localuser.getAllUsers()) << endl;
                }
                if (Searchedchat.size() == 0) {
                    cout << F_RED << "No chat found!" << F_RESET << endl;
                }
                cout << F_RESET;
            } else if (input == "2") {
                system("cls");
                vector<Private_Chat*> Searchedchat = localuser.get_Sorted_private_chats();

                cout << F_YELLOW;
                for (int i = 0 ; i < Searchedchat.size(); i++) {
                    cout << i+1 << "_ " << Searchedchat[i]->getConversationName(localuser.GetID(),
                        localuser.getAllUsers()) << endl;
                }
                if (Searchedchat.size() == 0) {
                    cout << F_RED << "No users found!" << F_RESET << endl;
                }
                cout << F_RESET;
            } else if (input == "3") {
                system("cls");

                cout << F_MAGENTA << "Choose one of this chats:\n" << F_RESET;
                cout << F_YELLOW;
                for (int i = 0 ; i < chats.size(); i++) {
                    cout << i+1 << "_ " << chats[i]->getConversationName(localuser.GetID(),
                        localuser.getAllUsers()) << endl;
                }
                if (chats.size() == 0) {
                    cout << F_RED << "no chat found!" << F_RESET << endl;
                }
                cout << F_RESET;
                getline(cin, input);
                if (input > to_string(chats.size()) || input < "1") {
                    cout << F_RED << "Please enter a valid option\n" << F_RESET;
                } else {
                    vector<pair<string, string>> result = localuser.get_messages(stoi(input));
                    string lu = localuser.GetUsername();

                    cout << endl << F_BRIGHT_CYAN << "Messages:\n";
                    for (auto p : result) {
                        if (p.first == lu) {
                            cout << F_BRIGHT_YELLOW << p.first << ": " << p.second << endl << F_RESET;
                        }
                        else {
                            cout << F_BRIGHT_BLUE << p.first << ": " << p.second << endl << F_RESET;
                        }
                    }
                    if (result.size() == 0) {
                        cout << F_RED << "there is no message in this chat!" << F_RESET << endl;
                    }
                    while(true) {
                        cout << F_MAGENTA << "1. send text message\n";
                        cout << "2. send voice message\n";
                        cout << "3. Exit\n" << F_RESET;
                        string input2;
                        getline(cin, input2);
                        if (input2 != "1" && input2 != "2" && input2 != "3") {
                            cout << F_RED << "Please enter a valid option\n" << F_RESET;
                        }
                        if (input2 == "1") {
                            cout << F_MAGENTA << "Enter your text\n";
                            cout << F_YELLOW;
                            string txt;
                            getline(cin, txt);
                            auto txt1 = make_unique<Text_Message>(txt, localuser.GetID());
                            //allpvs[1]->addMessage(move(txt1));
                            int chatid = localuser.get_chat_ID(stoi(input));
                            localuser.add_messages(chatid, move(txt1));
                            break;
                        } else if (input2 == "2") {
                            cout << F_MAGENTA << "Enter your duration voice\n";
                            cout << F_YELLOW;
                            string voice;
                            getline(cin, voice);
                            try {
                                AuthManager::chech_number(voice);
                                auto voice1 = make_unique<Voice_Message>(stoi(voice), localuser.GetID());
                                //allpvs[1]->addMessage(move(txt1));
                                int chatid = localuser.get_chat_ID(stoi(input));
                                localuser.add_messages(chatid, move(voice1));
                            } catch (const InvalidNumberException& e) {
                                cout << F_RED << "Please enter a valid option\n" << F_RESET;
                            }
                            break;
                        } else if (input2 == "3") {
                            break;
                        }
                    }
                }
            }
        } else if (input == "3") {
            auto chats = localuser.get_private_chats();
            system("cls");
            cout << F_MAGENTA << "Your chats are:\n" << F_RESET;
            cout << F_YELLOW;
            for (int i = 0 ; i < chats.size(); i++) {
                cout << i+1 << "_ " << chats[i]->getConversationName(localuser.GetID(),
                    localuser.getAllUsers()) << endl;
            }
            cout << F_RESET;

            cout << F_MAGENTA << "Enter Username :\n" << F_RESET;
            getline(cin, input);
            try {
                AuthManager::chech_Exist_chat(localuser.getAllUsers(), localuser.get_private_chats(), input);
                localuser.add_private_chat(localuser.GetID(), localuser.get_ID_by_username(input));
                cout << F_GREEN << "Your private chat created\n" << F_RESET;
            } catch (const ExitUserNameException& e) {
                cout << F_RED << e.what() << F_RESET;
                cout << endl;
            } catch (const PrivateChatAlreadyExistsException& e) {
                cout << F_RED << e.what() << F_RESET;
                cout << endl;
            }
        } else if (input == "4") {
            system("cls");
            return;
        } else {
            cout << F_RED << "Please enter a valid option\n";
        }
        system("pause");
        system("cls");
    }
}
