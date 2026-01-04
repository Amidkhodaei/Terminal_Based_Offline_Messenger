cmake_minimum_required(VERSION 3.29)
project(Terminal_Based_Offline_Messenger)

set(CMAKE_CXX_STANDARD 20)

add_executable(Terminal_Based_Offline_Messenger main.cpp
        User.cpp
        User.h
        Local_User.cpp
        Local_User.h
        Conversations.cpp
        Conversations.h
        Private_Chat.cpp
        Private_Chat.h
        Messages.cpp
        Messages.h
        Text_Message.cpp
        Text_Message.h
        Voice_Message.cpp
        Voice_Message.h
        FileManager.cpp
        FileManager.h
        AuthManager.cpp
        AuthManager.h
        ConsoleUI.cpp
        ConsoleUI.h
        Exceptions.h)
