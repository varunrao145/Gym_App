#include "Trainer.h"
#include "DietPlan.h"
#include "InputValidator.h"
#include "Member.h"
#include "WorkoutPlan.h"
#include <algorithm>

Trainer::Trainer(int id, const std::string &n, const std::string &uname,
                 const std::string &pwd)
    : User(uname, pwd, "Trainer"), trainerId(id), name(n) {}

int Trainer::getTrainerId() const { return trainerId; }
std::string Trainer::getName() const { return name; }

bool Trainer::canAcceptMoreMembers() const {
  return (int)assignedMembers.size() < MAX_MEMBERS;
}
bool Trainer::addMember(Member *m) {
  if (!canAcceptMoreMembers())
    return false;
  assignedMembers.push_back(m);
  return true;
}
void Trainer::removeMember(Member *m) {
  assignedMembers.erase(
      std::remove(assignedMembers.begin(), assignedMembers.end(), m),
      assignedMembers.end());
}
std::vector<Member *> Trainer::getAssignedMembers() const {
  return assignedMembers;
}

void Trainer::assignWorkoutPlan(Member *m) {
  std::string planName, ex, desc;
  int s, r;
  std::cout << "Plan name: ";
  std::cin.ignore();
  std::getline(std::cin, planName);
  WorkoutPlan *wp = new WorkoutPlan(planName);
  std::cout << "Add exercises (enter 'done' to finish):\n";
  while (true) {
    std::cout << "  Exercise (or 'done'): ";
    std::getline(std::cin, ex);
    if (ex == "done")
      break;
    std::cout << "  Sets: ";
    getValidInput(s);
    std::cout << "  Reps: ";
    getValidInput(r);
    std::cin.ignore();
    std::cout << "  Description: ";
    std::getline(std::cin, desc);
    wp->addExercise(ex, s, r, desc);
  }
  m->setWorkoutPlan(wp);
  std::cout << "Workout plan '" << planName << "' assigned to " << m->getName()
            << ".\n";
}

void Trainer::updateWorkoutPlan(Member *m) {
  std::cout << "Updating workout plan for " << m->getName() << ".\n";
  assignWorkoutPlan(m);
}

void Trainer::assignDietPlan(Member *m) {
  std::string planName, meal;
  int cal;
  float p, c, f;
  std::cout << "Diet plan name : ";
  std::cin.ignore();
  std::getline(std::cin, planName);
  std::cout << "Total Calories : ";
  getValidInput(cal);
  std::cout << "Protein (g)    : ";
  getValidInput(p);
  std::cout << "Carbs   (g)    : ";
  getValidInput(c);
  std::cout << "Fats    (g)    : ";
  getValidInput(f);
  DietPlan *dp = new DietPlan(planName, cal, p, c, f);
  std::cin.ignore();
  std::cout << "Add meals (enter 'done' to finish):\n";
  while (true) {
    std::cout << "  Meal (or 'done'): ";
    std::getline(std::cin, meal);
    if (meal == "done")
      break;
    dp->addMeal(meal);
  }
  m->setDietPlan(dp);
  std::cout << "Diet plan '" << planName << "' assigned to " << m->getName()
            << ".\n";
}

void Trainer::viewMemberProgress(Member *m) { m->trackProgress(); }

static Member *pickMember(const std::vector<Member *> &list) {
  if (list.empty()) {
    std::cout << "No members assigned.\n";
    return nullptr;
  }
  std::cout << "Select member:\n";
  for (size_t i = 0; i < list.size(); ++i)
    std::cout << "  " << (i + 1) << ". " << list[i]->getName()
              << " (ID:" << list[i]->getMemberId() << ")\n";
  std::cout << "  0. Back\nChoice: ";
  int idx;
  getValidInput(idx);
  if (idx >= 1 && idx <= (int)list.size())
    return list[idx - 1];
  return nullptr;
}

void Trainer::showDashboard() {
  int ch;
  do {
    std::cout << "\n=== TRAINER DASHBOARD: " << name << " ("
              << assignedMembers.size() << "/" << MAX_MEMBERS
              << " members) ===\n";
    std::cout << "  1. View Assigned Members\n";
    std::cout << "  2. View Member Profile\n";
    std::cout << "  3. View Member Progress (Weight/BMI)\n";
    std::cout << "  4. View Member Workout Plan\n";
    std::cout << "  5. View Member Diet Plan\n";
    std::cout << "  6. Assign / Update Workout Plan\n";
    std::cout << "  7. Assign / Update Diet Plan\n";
    std::cout << "  0. Logout\n";
    std::cout << "Choice: ";
    getValidInput(ch);

    if (ch == 1) {
      std::cout << "\n--- Assigned Members ---\n";
      if (assignedMembers.empty()) {
        std::cout << "  (none)\n";
        continue;
      }
      for (size_t i = 0; i < assignedMembers.size(); ++i)
        std::cout << "  " << (i + 1) << ". " << assignedMembers[i]->getName()
                  << "  [" << assignedMembers[i]->getMembershipType() << "]\n";
    } else if (ch == 2) {
      Member *m = pickMember(assignedMembers);
      if (m)
        m->viewMembershipDetails();
    } else if (ch == 3) {
      Member *m = pickMember(assignedMembers);
      if (m)
        viewMemberProgress(m);
    } else if (ch == 4) {
      Member *m = pickMember(assignedMembers);
      if (m)
        m->viewWorkoutPlan();
    } else if (ch == 5) {
      Member *m = pickMember(assignedMembers);
      if (m)
        m->viewDietPlan();
    } else if (ch == 6) {
      Member *m = pickMember(assignedMembers);
      if (m)
        assignWorkoutPlan(m);
    } else if (ch == 7) {
      Member *m = pickMember(assignedMembers);
      if (m)
        assignDietPlan(m);
    }
  } while (ch != 0);
}