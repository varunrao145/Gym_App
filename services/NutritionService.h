#pragma once
#include <string>

class Member;
class DietPlan;

class NutritionService {
public:
    DietPlan* generateDietPlan(const std::string& bmiCategory);
    void      assignDietPlan(Member* m, const std::string& bmiCategory);
    DietPlan* getDietPlan(int memberId) const;
};
