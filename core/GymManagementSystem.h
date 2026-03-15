#pragma once
#include "AuthService.h"
#include "MemberManager.h"
#include "TrainerManager.h"
#include "WorkoutManager.h"
#include "NutritionService.h"
#include "StatisticsService.h"
#include "BMICalculator.h"
#include "DataStorage.h"

class GymManagementSystem {
private:
    AuthService       auth;
    MemberManager     memberMgr;
    TrainerManager    trainerMgr;
    WorkoutManager    workoutMgr;
    NutritionService  nutritionSvc;
    StatisticsService statsSvc;
    BMICalculator     bmiCalc;
    DataStorage       storage;

    int memberIdCtr  = 1;
    int trainerIdCtr = 1;
    int adminIdCtr   = 1;

    void registerMemberFlow();
    void registerTrainerFlow();
    void registerAdminFlow();
    void loginFlow();

public:
    GymManagementSystem();
    void run();
};
