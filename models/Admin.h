#pragma once
#include "User.h"
#include <string>
#include <vector>

class Member;
class Trainer;

class Admin : public User {
private:
    int         adminId;
    std::string name;
    std::vector<Member*>  members;
    std::vector<Trainer*> trainers;

public:
    Admin(int id, const std::string& n,
          const std::string& uname, const std::string& pwd);
    int     getAdminId() const;
    std::string getName() const;

    void    addMember(Member* m);
    void    removeMember(int memberId);
    void    updateMember(Member* m);
    void    addTrainer(Trainer* t);
    void    removeTrainer(int trainerId);
    void    viewStatistics()      const;
    void    manageMembershipPlans() const;

    void showDashboard() override;
};