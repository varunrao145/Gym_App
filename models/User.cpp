#include "User.h"

User::User(std::string uname, std::string pwd, std::string r)
    : username(uname), password(pwd), role(r) {}

std::string User::getUsername() const { return username; }

std::string User::getPassword() const { return password; }

std::string User::getRole() const { return role; }

bool User::authenticate(const std::string& pwd) const { return password == pwd; }

User::~User() {}