#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H
#include <exception>
#include <string>

using namespace std;

class ExitUserNameException : public exception {
    string msg;

public:
    ExitUserNameException(const string& message): msg(message) {};
    const char* what() const throw() { return msg.c_str(); };
};

class PasswordException : public exception {
    string msg;

public:
    PasswordException(const string& message): msg(message) {};
    const char* what() const throw() { return msg.c_str(); };
};

class fullnameException : public exception {
    string msg;

public:
    fullnameException(const string& message): msg(message) {};
    const char* what() const throw() { return msg.c_str(); };
};

class InvalidBirthDateException : public exception {
    string msg;

public:
    InvalidBirthDateException(const string& message): msg(message) {};
    const char* what() const throw() { return msg.c_str(); };
};

class LoginFailedException : public exception {
    string msg;

public:
    LoginFailedException(const string& message): msg(message) {};
    const char* what() const throw() { return msg.c_str(); };
};

class InvalidNumberException : public exception {
    string msg;

public:
    InvalidNumberException(const string& message): msg(message) {};
    const char* what() const throw() { return msg.c_str(); };
};

class PrivateChatAlreadyExistsException : public exception {
    string msg;

public:
    PrivateChatAlreadyExistsException(const string& message): msg(message) {};
    const char* what() const throw() { return msg.c_str(); };
};

#endif //EXCEPTIONS_H
