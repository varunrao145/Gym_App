#pragma once
#include <string>

class User {
protected:
    std::string username;
    std::string password;
    std::string role;

public:
    User(std::string uname, std::string pwd, std::string r);
    std::string getUsername() const;
    std::string getPassword() const;
    std::string getRole() const;
    bool authenticate(const std::string& pwd) const;
    virtual void showDashboard() = 0; // pure virtual
    virtual ~User();
};