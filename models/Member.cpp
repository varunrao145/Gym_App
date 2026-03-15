#include "Member.h"
#include "Trainer.h"
#include "BMICalculator.h"
#include <iomanip>
#include "InputValidator.h"

Member::Member(int id, const std::string& n, int a, const std::string& g,
               float h, float w, const std::string& uname, const std::string& pwd,
               const std::string& memType, const std::string& start, const std::string& expiry)
    : User(uname, pwd, "Member"),
      memberId(id), name(n), age(a), gender(g), height(h), weight(w),
      membershipType(memType), startDate(start), expiryDate(expiry),
      trainer(nullptr), workoutPlan(nullptr), dietPlan(nullptr), balance(0.0f)
{ weightHistory.push_back(w); }

void Member::setAvailableTrainers(const std::vector<Trainer*>& t) { availableTrainers = t; }
void Member::setWorkoutPlan(WorkoutPlan* wp) { workoutPlan = wp; }
void Member::setDietPlan(DietPlan* dp)       { dietPlan   = dp; }

int         Member::getMemberId()       const { return memberId; }
std::string Member::getName()           const { return name; }
int         Member::getAge()            const { return age; }
std::string Member::getGender()         const { return gender; }
float       Member::getHeight()         const { return height; }
float       Member::getWeight()         const { return weight; }
std::string Member::getMembershipType() const { return membershipType; }
Trainer*    Member::getTrainer()        const { return trainer; }

void Member::updateProfile(float newH, float newW) {
    height = newH; weight = newW;
    weightHistory.push_back(newW);
    BMICalculator calc;
    float bmi = calc.calculateBMI(weight, height);
    bmiHistory.push_back(bmi);
    std::cout << "Profile updated. BMI: " << std::fixed << std::setprecision(2)
              << bmi << " [" << calc.getBMICategory(bmi) << "]\n";
}
void Member::addBMIRecord(float bmi) { bmiHistory.push_back(bmi); }

bool Member::chooseTrainer(Trainer* t) {
    if (!t->canAcceptMoreMembers()) {
        std::cout << "Trainer " << t->getName() << " is full.\n"; return false;
    }
    if (t->addMember(this)) { trainer = t; return true; }
    return false;
}

void Member::viewMembershipDetails() const {
    BMICalculator calc;
    float bmi = calc.calculateBMI(weight, height);
    std::cout << "\n=== MEMBER PROFILE ===\n";
    std::cout << "  ID         : " << memberId      << "\n";
    std::cout << "  Name       : " << name          << "\n";
    std::cout << "  Age        : " << age           << "\n";
    std::cout << "  Gender     : " << gender        << "\n";
    std::cout << "  Height     : " << height        << " m\n";
    std::cout << "  Weight     : " << weight        << " kg\n";
    std::cout << "  BMI        : " << std::fixed << std::setprecision(2)
              << bmi << " [" << calc.getBMICategory(bmi) << "]\n";
    std::cout << "  Membership : " << membershipType << "\n";
    std::cout << "  Valid      : " << startDate << " to " << expiryDate << "\n";
    std::cout << "  Trainer    : " << (trainer ? trainer->getName() : "Not assigned") << "\n";
    std::cout << "  Balance    : Rs. " << std::fixed << std::setprecision(2) << balance << "\n";
    std::cout << "======================\n";
}

void Member::viewWorkoutPlan() const {
    if (workoutPlan) workoutPlan->displayPlan();
    else std::cout << "No workout plan assigned yet.\n";
}
void Member::viewDietPlan() const {
    if (dietPlan) dietPlan->displayDietPlan();
    else std::cout << "No diet plan assigned yet.\n";
}
void Member::trackProgress() const {
    BMICalculator calc;
    std::cout << "\n=== PROGRESS: " << name << " ===\n";
    std::cout << "  Weight History:\n";
    for (size_t i = 0; i < weightHistory.size(); ++i)
        std::cout << "    [" << (i+1) << "] " << weightHistory[i] << " kg\n";
    std::cout << "  BMI History:\n";
    if (bmiHistory.empty()) std::cout << "    (no records yet)\n";
    for (size_t i = 0; i < bmiHistory.size(); ++i)
        std::cout << "    [" << (i+1) << "] " << std::fixed << std::setprecision(2)
                  << bmiHistory[i] << " [" << calc.getBMICategory(bmiHistory[i]) << "]\n";
    std::cout << "======================\n";
}

void Member::topUpBalance(float amount) {
    balance += amount;
    std::cout << "Added payment/top-up of Rs." << amount << "  |  Total Balance: Rs." << balance << "\n";
}

void Member::showDashboard() {
    int ch;
    do {
        std::cout << "\n=== MEMBER DASHBOARD: " << name << " ===\n";
        std::cout << "  1. View Profile & Membership\n";
        std::cout << "  2. Choose / Change Trainer\n";
        std::cout << "  3. View Workout Plan\n";
        std::cout << "  4. View Diet Plan\n";
        std::cout << "  5. Track Progress\n";
        std::cout << "  6. Update Profile (Height/Weight)\n";
        std::cout << "  7. Top Up Balance / Make Payment\n";
        if (membershipType == "Premium" || membershipType == "premium") {
            std::cout << "  8. [PREMIUM] Access VIP Features\n";
        }
        std::cout << "  0. Logout\n";
        std::cout << "Choice: "; getValidInput(ch);

        if (ch == 1) { viewMembershipDetails(); }
        else if (ch == 2) {
            if (availableTrainers.empty()) {
                std::cout << "No trainers available.\n";
            } else {
                std::cout << "\nAvailable Trainers:\n";
                for (size_t i = 0; i < availableTrainers.size(); ++i)
                    std::cout << "  " << (i+1) << ". " << availableTrainers[i]->getName()
                              << "  (" << availableTrainers[i]->getAssignedMembers().size()
                              << "/" << Trainer::MAX_MEMBERS << " slots)\n";
                std::cout << "  0. Cancel\nSelect: ";
                int idx; getValidInput(idx);
                if (idx >= 1 && idx <= (int)availableTrainers.size()) {
                    if (chooseTrainer(availableTrainers[idx-1]))
                        std::cout << "Trainer " << trainer->getName() << " assigned!\n";
                }
            }
        }
        else if (ch == 3) { viewWorkoutPlan(); }
        else if (ch == 4) { viewDietPlan(); }
        else if (ch == 5) { trackProgress(); }
        else if (ch == 6) {
            float h, w;
            std::cout << "New Height (m)  : "; getValidInput(h);
            std::cout << "New Weight (kg) : "; getValidInput(w);
            updateProfile(h, w);
        }
        else if (ch == 7) {
            float amt; std::cout << "Top-up / Payment amount Rs.: "; getValidInput(amt);
            topUpBalance(amt);
        }
        else if (ch == 8 && (membershipType == "Premium" || membershipType == "premium")) {
            std::cout << "\n>>> VIP FEATURE UNLOCKED: Premium Spa reservation is confirmed for you! Enjoy!\n";
        }
        else if (ch == 8) {
            std::cout << "Invalid choice.\n";
        }
    } while (ch != 0);
}