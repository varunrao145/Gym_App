#pragma once
#include "User.h"
#include "WorkoutPlan.h"
#include "DietPlan.h"
#include <string>
#include <vector>

class Trainer; // forward declaration — breaks circular include

class Member : public User {
private:
    int         memberId;
    std::string name;
    int         age;
    std::string gender;
    float       height, weight;
    std::string membershipType;
    std::string startDate, expiryDate;

    std::vector<float>    weightHistory;
    std::vector<float>    bmiHistory;

    Trainer*     trainer;
    WorkoutPlan* workoutPlan;
    DietPlan*    dietPlan;

    float balance;

    // Populated by GymManagementSystem before showDashboard()
    std::vector<Trainer*> availableTrainers;

public:
    Member(int id, const std::string& n, int age, const std::string& gender,
           float h, float w, const std::string& uname, const std::string& pwd,
           const std::string& memType  = "Basic",
           const std::string& start    = "2026-03-15",
           const std::string& expiry   = "2027-03-15");

    // Setters / setup
    void setAvailableTrainers(const std::vector<Trainer*>& t);
    void setWorkoutPlan(WorkoutPlan* wp);
    void setDietPlan(DietPlan* dp);

    // Getters
    int         getMemberId()      const;
    std::string getName()          const;
    int         getAge()           const;
    std::string getGender()        const;
    float       getHeight()        const;
    float       getWeight()        const;
    std::string getMembershipType()const;
    Trainer*    getTrainer()       const;

    // Operations
    void updateProfile(float newHeight, float newWeight);
    void addBMIRecord(float bmi);
    bool chooseTrainer(Trainer* t);
    void viewMembershipDetails() const;
    void viewWorkoutPlan()       const;
    void viewDietPlan()          const;
    void trackProgress()         const;
    void topUpBalance(float amount);

    void showDashboard() override;
};