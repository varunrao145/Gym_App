#include "WorkoutManager.h"
#include "WorkoutPlan.h"
#include "Member.h"

WorkoutPlan* WorkoutManager::generateWorkoutPlan(const std::string& cat) {
    WorkoutPlan* wp = nullptr;
    if (cat == "Underweight") {
        wp = new WorkoutPlan("Weight Gain Plan");
        wp->addExercise("Deadlift",         4, 5,  "Heavy compound — full body");
        wp->addExercise("Bench Press",      4, 5,  "Chest mass builder");
        wp->addExercise("Barbell Squat",    4, 5,  "Legs and core strength");
        wp->addExercise("Overhead Press",   3, 8,  "Shoulder press");
        wp->addExercise("Barbell Row",      3, 8,  "Back thickness");
    } else if (cat == "Normal") {
        wp = new WorkoutPlan("Maintenance Plan");
        wp->addExercise("Push-ups",         3, 15, "Chest and triceps");
        wp->addExercise("Pull-ups",         3, 10, "Back and biceps");
        wp->addExercise("Goblet Squat",     3, 15, "Legs and stability");
        wp->addExercise("Plank",            3, 60, "Core — hold 60 sec");
        wp->addExercise("Jump Rope",        3, 3,  "3-min cardio rounds");
    } else if (cat == "Overweight") {
        wp = new WorkoutPlan("Weight Loss Plan");
        wp->addExercise("Treadmill Run",    1, 30, "30-min moderate pace");
        wp->addExercise("Burpees",          3, 10, "High-intensity full body");
        wp->addExercise("Mountain Climbers",3, 20, "Core + cardio");
        wp->addExercise("Cycling",          1, 20, "20-min steady state");
        wp->addExercise("Jump Rope",        3, 5,  "5-min rounds");
    } else { // Obese
        wp = new WorkoutPlan("Beginner Cardio Plan");
        wp->addExercise("Brisk Walking",    1, 30, "30-min outdoor/treadmill");
        wp->addExercise("Seated Cycling",   1, 20, "Low-impact 20 min");
        wp->addExercise("Chair Squats",     3, 15, "Assisted bodyweight squat");
        wp->addExercise("Wall Push-ups",    3, 15, "Upper body — low impact");
        wp->addExercise("Stretching",       1, 10, "10-min cool down");
    }
    return wp;
}

void WorkoutManager::assignWorkoutPlan(Member* m, const std::string& cat) {
    m->setWorkoutPlan(generateWorkoutPlan(cat));
}

WorkoutPlan* WorkoutManager::fetchWorkoutPlan(int /*memberId*/) const {
    return nullptr; // placeholder — data lives on Member object
}
