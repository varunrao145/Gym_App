#include "AuthService.h"
#include "../models/Member.h"
#include "../models/Trainer.h"
#include "../models/Admin.h"

void AuthService::registerUser(User* u)   { users.push_back(u); }
void AuthService::registerMember(Member* m){ users.push_back(m); members.push_back(m); }
void AuthService::registerTrainer(Trainer* t){ users.push_back(t); trainers.push_back(t); }
void AuthService::registerAdmin(Admin* a) {
    users.push_back(a); admins.push_back(a);
    for (Member*  m : members)  a->addMember(m);
    for (Trainer* t : trainers) a->addTrainer(t);
}

User* AuthService::login(const std::string& uname, const std::string& pwd) const {
    for (User* u : users)
        if (u->getUsername() == uname && u->authenticate(pwd)) return u;
    return nullptr;
}
bool AuthService::validateUser(const std::string& uname, const std::string& pwd) const {
    return login(uname, pwd) != nullptr;
}

bool AuthService::isUsernameTaken(const std::string& uname) const {
    for (User* u : users) {
        if (u->getUsername() == uname) return true;
    }
    return false;
}

std::vector<Member*>  AuthService::getMembers()  const { return members; }
std::vector<Trainer*> AuthService::getTrainers() const { return trainers; }