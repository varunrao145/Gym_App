#include "BMICalculator.h"

float BMICalculator::calculateBMI(float weight, float height) const {
    if (height <= 0.0f) return 0.0f;
    return weight / (height * height);
}

std::string BMICalculator::getBMICategory(float bmi) const {
    if (bmi < 18.5f) return "Underweight";
    if (bmi < 25.0f) return "Normal";
    if (bmi < 30.0f) return "Overweight";
    return "Obese";
}