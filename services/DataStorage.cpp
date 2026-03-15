#include "DataStorage.h"
#include "Member.h"
#include "Trainer.h"
#include "Admin.h"
#include <algorithm>
#include <fstream>
#include <sstream>

// Basic getters/setters
void DataStorage::saveMember(Member* m)  { members.push_back(m); }
std::vector<Member*> DataStorage::loadMembers() const { return members; }
void DataStorage::deleteMember(int id) {
    members.erase(std::remove_if(members.begin(), members.end(),
        [id](Member* m){ return m->getMemberId() == id; }), members.end());
}

void DataStorage::saveTrainer(Trainer* t) { trainers.push_back(t); }
std::vector<Trainer*> DataStorage::loadTrainers() const { return trainers; }
void DataStorage::deleteTrainer(int id) {
    trainers.erase(std::remove_if(trainers.begin(), trainers.end(),
        [id](Trainer* t){ return t->getTrainerId() == id; }), trainers.end());
}

void DataStorage::saveAdmin(Admin* a) { admins.push_back(a); }
std::vector<Admin*> DataStorage::loadAdmins() const { return admins; }

// Persistence Operations using text
void DataStorage::loadAllData() {
    std::ifstream adminFile("data/admins.txt");
    if (adminFile.is_open()) {
        std::string line;
        while (std::getline(adminFile, line)) {
            std::stringstream ss(line);
            std::string temp;
            int id;
            std::string n, u, p;
            
            std::getline(ss, temp, '|'); id = std::stoi(temp);
            std::getline(ss, n, '|');
            std::getline(ss, u, '|');
            std::getline(ss, p, '|');
            admins.push_back(new Admin(id, n, u, p));
        }
        adminFile.close();
    }

    std::ifstream trainerFile("data/trainers.txt");
    if (trainerFile.is_open()) {
        std::string line;
        while (std::getline(trainerFile, line)) {
            std::stringstream ss(line);
            std::string temp;
            int id;
            std::string n, u, p;
            
            std::getline(ss, temp, '|'); id = std::stoi(temp);
            std::getline(ss, n, '|');
            std::getline(ss, u, '|');
            std::getline(ss, p, '|');
            trainers.push_back(new Trainer(id, n, u, p));
        }
        trainerFile.close();
    }

    std::ifstream memFile("data/members.txt");
    if (memFile.is_open()) {
        std::string line;
        while (std::getline(memFile, line)) {
            std::stringstream ss(line);
            std::string temp;
            int id, age;
            std::string n, gen, uname, pwd, memType;
            float h, w;
            
            std::getline(ss, temp, '|'); id = std::stoi(temp);
            std::getline(ss, n, '|');
            std::getline(ss, temp, '|'); age = std::stoi(temp);
            std::getline(ss, gen, '|');
            std::getline(ss, temp, '|'); h = std::stof(temp);
            std::getline(ss, temp, '|'); w = std::stof(temp);
            std::getline(ss, uname, '|');
            std::getline(ss, pwd, '|');
            std::getline(ss, memType, '|');
            
            members.push_back(new Member(id, n, age, gen, h, w, uname, pwd, memType));
        }
        memFile.close();
    }
}

void DataStorage::saveAllData() {
    std::ofstream adminFile("data/admins.txt");
    if (adminFile.is_open()) {
        for (Admin* a : admins) {
            adminFile << a->getAdminId() << "|" << a->getName() << "|"
                      << a->getUsername() << "|" << a->getPassword() << "\n";
        }
        adminFile.close();
    }

    std::ofstream trainerFile("data/trainers.txt");
    if (trainerFile.is_open()) {
        for (Trainer* t : trainers) {
            trainerFile << t->getTrainerId() << "|" << t->getName() << "|"
                        << t->getUsername() << "|" << t->getPassword() << "\n";
        }
        trainerFile.close();
    }

    std::ofstream memFile("data/members.txt");
    if (memFile.is_open()) {
        for (Member* m : members) {
            memFile << m->getMemberId() << "|" << m->getName() << "|"
                    << m->getAge() << "|" << m->getGender() << "|"
                    << m->getHeight() << "|" << m->getWeight() << "|"
                    << m->getUsername() << "|" << m->getPassword() << "|"
                    << m->getMembershipType() << "\n";
        }
        memFile.close();
    }
}
