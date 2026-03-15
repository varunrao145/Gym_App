#pragma once
#include "User.h"
#include <string>
#include <vector>

class Member; // forward declaration

class Trainer : public User {
private:
    int         trainerId;
    std::string name;
    std::vector<Member*> assignedMembers;

public:
    static const int MAX_MEMBERS = 5;

    Trainer(int id, const std::string& n,
            const std::string& uname, const std::string& pwd);

    int         getTrainerId() const;
    std::string getName()      const;

    bool                  canAcceptMoreMembers() const;
    bool                  addMember(Member* m);
    void                  removeMember(Member* m);
    std::vector<Member*>  getAssignedMembers() const;

    void assignWorkoutPlan(Member* m);
    void updateWorkoutPlan(Member* m);
    void assignDietPlan(Member* m);
    void viewMemberProgress(Member* m);

    void showDashboard() override;
};