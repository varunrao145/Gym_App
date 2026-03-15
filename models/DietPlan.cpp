#include "DietPlan.h"

DietPlan::DietPlan()
    : planName("Default Diet Plan"), calories(2000), protein(150.0f),
      carbs(200.0f), fats(65.0f) {
  addMeal("Breakfast : Oats + 4 Eggs");
  addMeal("Lunch     : Chicken Breast + Brown Rice + Veggies");
  addMeal("Snack     : Protein Shake + Banana");
  addMeal("Dinner    : Grilled Fish + Salad");
}
DietPlan::DietPlan(const std::string &name, int cal, float p, float c, float f)
    : planName(name), calories(cal), protein(p), carbs(c), fats(f) {}

void DietPlan::addMeal(const std::string &meal) { meals.push_back(meal); }

void DietPlan::displayDietPlan() const {
  std::cout << "\n--- Diet Plan: " << planName << " ---\n";
  std::cout << "  Calories : " << calories << " kcal\n";
  std::cout << "  Protein  : " << protein << " g\n";
  std::cout << "  Carbs    : " << carbs << " g\n";
  std::cout << "  Fats     : " << fats << " g\n";
  std::cout << "  Meals:\n";
  if (meals.empty())
    std::cout << "    (none)\n";
  for (size_t i = 0; i < meals.size(); ++i)
    std::cout << "    " << (i + 1) << ". " << meals[i] << "\n";
  std::cout << "  " << std::string(40, '-') << "\n";
}
std::string DietPlan::getPlanName() const { return planName; }
void DietPlan::setMacros(int cal, float p, float c, float f) {
  calories = cal;
  protein = p;
  carbs = c;
  fats = f;
}