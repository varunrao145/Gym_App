#include "NutritionService.h"
#include "DietPlan.h"
#include "Member.h"

DietPlan* NutritionService::generateDietPlan(const std::string& cat) {
    DietPlan* dp = nullptr;
    if (cat == "Underweight") {
        dp = new DietPlan("High-Calorie Gain Plan", 3200, 200, 380, 100);
        dp->addMeal("Breakfast : 6 eggs + oats + full cream milk + banana");
        dp->addMeal("Mid-Morning: Peanut butter sandwich + milk");
        dp->addMeal("Lunch     : Beef rice bowl + veggies + dal");
        dp->addMeal("Snack     : Mass gainer shake + nuts");
        dp->addMeal("Dinner    : Chicken pasta + garlic bread");
    } else if (cat == "Normal") {
        dp = new DietPlan("Balanced Maintenance Plan", 2200, 155, 250, 72);
        dp->addMeal("Breakfast : 3 eggs + oats + fruits");
        dp->addMeal("Lunch     : Chicken breast + brown rice + salad");
        dp->addMeal("Snack     : Protein shake + apple");
        dp->addMeal("Dinner    : Fish fillet + quinoa + veggies");
    } else if (cat == "Overweight") {
        dp = new DietPlan("Calorie Deficit Plan", 1800, 165, 175, 58);
        dp->addMeal("Breakfast : 3 egg whites + oats + green tea");
        dp->addMeal("Lunch     : Grilled chicken + salad + lemon water");
        dp->addMeal("Snack     : Low-fat yogurt + cucumber");
        dp->addMeal("Dinner    : Steamed fish + stir-fried veggies");
    } else { // Obese
        dp = new DietPlan("Strict Deficit Plan", 1500, 150, 145, 48);
        dp->addMeal("Breakfast : 2 boiled eggs + 1 toast + black coffee");
        dp->addMeal("Lunch     : Boiled chicken + steamed veg + water");
        dp->addMeal("Snack     : apple or cucumber");
        dp->addMeal("Dinner    : Clear soup + leafy salad");
    }
    return dp;
}

void NutritionService::assignDietPlan(Member* m, const std::string& cat) {
    m->setDietPlan(generateDietPlan(cat));
}

DietPlan* NutritionService::getDietPlan(int /*memberId*/) const {
    return nullptr; // placeholder — data lives on Member object
}
