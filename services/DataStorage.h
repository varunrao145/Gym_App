#pragma once
#include <vector>
#include <string>

class Member;
class Trainer;
class Admin;

class DataStorage {
private:
    std::vector<Member*>  members;
    std::vector<Trainer*> trainers;
    std::vector<Admin*>   admins;

public:
    void                  saveMember(Member* m);
    std::vector<Member*>  loadMembers() const;
    void                  deleteMember(int memberId);

    void                   saveTrainer(Trainer* t);
    std::vector<Trainer*>  loadTrainers() const;
    void                   deleteTrainer(int trainerId);

    void                 saveAdmin(Admin* a);
    std::vector<Admin*>  loadAdmins() const;

    void loadAllData();
    void saveAllData();
};
