#pragma once
#include <string>

class BMICalculator {
public:
    float       calculateBMI(float weight, float height) const;
    std::string getBMICategory(float bmi) const;
};