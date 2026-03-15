#pragma once
#include <string>
#include <vector>
#include <iostream>

class WorkoutPlan {
private:
    std::string              planName;
    std::vector<std::string> exercises;
    std::vector<int>         sets;
    std::vector<int>         reps;
    std::vector<std::string> descriptions;

public:
    WorkoutPlan();
    WorkoutPlan(const std::string& name);

    void addExercise(const std::string& exercise, int s, int r, const std::string& desc);
    void removeExercise(const std::string& exercise);
    void displayPlan() const;
    bool isEmpty() const;

    std::string getPlanName() const;
    void        setPlanName(const std::string& name);
};