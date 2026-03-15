#include "Admin.h"
#include "Member.h"
#include "Trainer.h"
#include "../services/StatisticsService.h"
#include <algorithm>
#include "../core/InputValidator.h"

Admin::Admin(int id, const std::string& n, const std::string& uname, const std::string& pwd)
    : User(uname, pwd, "Admin"), adminId(id), name(n) {}

int Admin::getAdminId() const { return adminId; }
std::string Admin::getName() const { return name; }

void Admin::addMember(Member* m)   { members.push_back(m); }
void Admin::addTrainer(Trainer* t) { trainers.push_back(t); }
void Admin::updateMember(Member*)  { std::cout << "Member record updated.\n"; }

void Admin::removeMember(int id) {
    auto it = std::find_if(members.begin(), members.end(),
                           [id](Member* m){ return m->getMemberId() == id; });
    if (it != members.end()) {
        std::cout << "Member '" << (*it)->getName() << "' removed.\n";
        members.erase(it);
    } else std::cout << "Member ID " << id << " not found.\n";
}
void Admin::removeTrainer(int id) {
    auto it = std::find_if(trainers.begin(), trainers.end(),
                           [id](Trainer* t){ return t->getTrainerId() == id; });
    if (it != trainers.end()) {
        std::cout << "Trainer '" << (*it)->getName() << "' removed.\n";
        trainers.erase(it);
    } else std::cout << "Trainer ID " << id << " not found.\n";
}

void Admin::viewStatistics() const {
    StatisticsService svc;
    svc.displayStatistics(members, trainers);
}
void Admin::manageMembershipPlans() const {
    std::cout << "\n=== MEMBERSHIP PLANS ===\n";
    std::cout << "  1. Basic    -- Rs. 2,000/month  (gym access only)\n";
    std::cout << "  2. Premium  -- Rs. 5,000/month  (all + personal trainer + VIP Spa) + Rs. 500 initial fee\n";
    std::cout << "========================\n";
}

void Admin::showDashboard() {
    int ch;
    do {
        std::cout << "\n=== ADMIN DASHBOARD: " << name << " ===\n";
        std::cout << "  1. View System Statistics\n";
        std::cout << "  2. View All Members\n";
        std::cout << "  3. View All Trainers\n";
        std::cout << "  4. Remove Member by ID\n";
        std::cout << "  5. Remove Trainer by ID\n";
        std::cout << "  6. Manage Membership Plans\n";
        std::cout << "  0. Logout\n";
        std::cout << "Choice: "; getValidInput(ch);

        if (ch == 1) { viewStatistics(); }
        else if (ch == 2) {
            std::cout << "\n--- All Members ---\n";
            if (members.empty()) { std::cout << "  (none)\n"; continue; }
            for (size_t i = 0; i < members.size(); ++i)
                std::cout << "  " << (i+1) << ". [ID:" << members[i]->getMemberId() << "] "
                          << members[i]->getName()
                          << "  " << members[i]->getMembershipType()
                          << "  Trainer: " << (members[i]->getTrainer()
                             ? members[i]->getTrainer()->getName() : "None") << "\n";
        }
        else if (ch == 3) {
            std::cout << "\n--- All Trainers ---\n";
            if (trainers.empty()) { std::cout << "  (none)\n"; continue; }
            for (size_t i = 0; i < trainers.size(); ++i)
                std::cout << "  " << (i+1) << ". [ID:" << trainers[i]->getTrainerId() << "] "
                          << trainers[i]->getName()
                          << "  (" << trainers[i]->getAssignedMembers().size()
                          << "/" << Trainer::MAX_MEMBERS << " members)\n";
        }
        else if (ch == 4) {
            int id; std::cout << "Enter Member ID to remove: "; getValidInput(id);
            removeMember(id);
        }
        else if (ch == 5) {
            int id; std::cout << "Enter Trainer ID to remove: "; getValidInput(id);
            removeTrainer(id);
        }
        else if (ch == 6) { manageMembershipPlans(); }
    } while (ch != 0);
}