#pragma once
#include "../models/User.h"
#include <vector>
#include <string>

class Member;
class Trainer;
class Admin;

class AuthService {
private:
    std::vector<User*>    users;
    std::vector<Member*>  members;
    std::vector<Trainer*> trainers;
    std::vector<Admin*>   admins;

public:
    void  registerUser(User* u);
    void  registerMember(Member* m);
    void  registerTrainer(Trainer* t);
    void  registerAdmin(Admin* a);

    User* login(const std::string& uname, const std::string& pwd) const;
    bool  validateUser(const std::string& uname, const std::string& pwd) const;
    bool  isUsernameTaken(const std::string& uname) const;

    std::vector<Member*>  getMembers()  const;
    std::vector<Trainer*> getTrainers() const;
};