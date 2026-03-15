#pragma once
#include <string>
#include <vector>
#include <iostream>

class DietPlan {
private:
    std::string              planName;
    std::vector<std::string> meals;
    int   calories;
    float protein;
    float carbs;
    float fats;

public:
    DietPlan();
    DietPlan(const std::string& name, int cal, float p, float c, float f);

    void addMeal(const std::string& meal);
    void displayDietPlan() const;

    std::string getPlanName() const;
    void setMacros(int cal, float p, float c, float f);
};