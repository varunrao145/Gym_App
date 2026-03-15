#include "StatisticsService.h"
#include "Member.h"
#include "Trainer.h"
#include "BMICalculator.h"
#include <iomanip>

int StatisticsService::totalMembers(const std::vector<Member*>& m)  const { return (int)m.size(); }
int StatisticsService::totalTrainers(const std::vector<Trainer*>& t) const { return (int)t.size(); }

float StatisticsService::averageBMI(const std::vector<Member*>& members) const {
    if (members.empty()) return 0.0f;
    BMICalculator calc;
    float total = 0;
    for (Member* m : members)
        total += calc.calculateBMI(m->getWeight(), m->getHeight());
    return total / members.size();
}

void StatisticsService::displayStatistics(const std::vector<Member*>& members,
                                          const std::vector<Trainer*>& trainers) const {
    BMICalculator calc;
    std::cout << "\n=== SYSTEM STATISTICS ===\n";
    std::cout << "  Total Members  : " << members.size()  << "\n";
    std::cout << "  Total Trainers : " << trainers.size() << "\n";
    std::cout << "  Average BMI    : " << std::fixed << std::setprecision(2)
              << averageBMI(members) << "\n";

    std::cout << "\n  --- Members ---\n";
    if (members.empty()) std::cout << "  (none)\n";
    for (size_t i = 0; i < members.size(); ++i) {
        float bmi = calc.calculateBMI(members[i]->getWeight(), members[i]->getHeight());
        std::cout << "  " << (i+1) << ". " << members[i]->getName()
                  << "  BMI:" << std::fixed << std::setprecision(1) << bmi
                  << " [" << calc.getBMICategory(bmi) << "]"
                  << "  Trainer: " << (members[i]->getTrainer()
                     ? members[i]->getTrainer()->getName() : "None") << "\n";
    }
    std::cout << "\n  --- Trainers ---\n";
    if (trainers.empty()) std::cout << "  (none)\n";
    for (size_t i = 0; i < trainers.size(); ++i)
        std::cout << "  " << (i+1) << ". " << trainers[i]->getName()
                  << "  (" << trainers[i]->getAssignedMembers().size()
                  << "/" << Trainer::MAX_MEMBERS << " members)\n";
    std::cout << "=========================\n";
}
