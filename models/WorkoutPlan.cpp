#include "WorkoutPlan.h"
#include <iomanip>

WorkoutPlan::WorkoutPlan() : planName("Default Plan") {
  addExercise("Push-ups", 3, 15, "Chest and triceps");
  addExercise("Squats", 3, 20, "Legs and glutes");
  addExercise("Plank", 3, 60, "Hold 60 sec -- core");
  addExercise("Jumping Jacks", 3, 30, "Cardio warm-up");
}
WorkoutPlan::WorkoutPlan(const std::string &name) : planName(name) {}

void WorkoutPlan::addExercise(const std::string &ex, int s, int r,
                              const std::string &desc) {
  exercises.push_back(ex);
  sets.push_back(s);
  reps.push_back(r);
  descriptions.push_back(desc);
}
void WorkoutPlan::removeExercise(const std::string &ex) {
  for (size_t i = 0; i < exercises.size(); ++i) {
    if (exercises[i] == ex) {
      exercises.erase(exercises.begin() + i);
      sets.erase(sets.begin() + i);
      reps.erase(reps.begin() + i);
      descriptions.erase(descriptions.begin() + i);
      std::cout << "Exercise '" << ex << "' removed.\n";
      return;
    }
  }
  std::cout << "Exercise not found.\n";
}
void WorkoutPlan::displayPlan() const {
  std::cout << "\n--- Workout Plan: " << planName << " ---\n";
  if (exercises.empty()) {
    std::cout << "  No exercises.\n";
    return;
  }
  std::cout << std::left << "  " << std::setw(22) << "Exercise" << std::setw(6)
            << "Sets" << std::setw(6) << "Reps"
            << "Description\n";
  std::cout << "  " << std::string(58, '-') << "\n";
  for (size_t i = 0; i < exercises.size(); ++i)
    std::cout << "  " << std::setw(22) << exercises[i] << std::setw(6)
              << sets[i] << std::setw(6) << reps[i] << descriptions[i] << "\n";
  std::cout << "  " << std::string(58, '-') << "\n";
}
bool WorkoutPlan::isEmpty() const { return exercises.empty(); }
std::string WorkoutPlan::getPlanName() const { return planName; }
void WorkoutPlan::setPlanName(const std::string &n) { planName = n; }