#pragma once
#include <string>

class Member;
class WorkoutPlan;

class WorkoutManager {
public:
    WorkoutPlan* generateWorkoutPlan(const std::string& bmiCategory);
    void         assignWorkoutPlan(Member* m, const std::string& bmiCategory);
    WorkoutPlan* fetchWorkoutPlan(int memberId) const;
};
