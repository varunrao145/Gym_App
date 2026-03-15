#include "GymManagementSystem.h"
#include "Member.h"
#include "Trainer.h"
#include "Admin.h"
#include <iostream>
#include <string>
#include "InputValidator.h"
#include <iomanip>

using std::cout; using std::cin; using std::string;

GymManagementSystem::GymManagementSystem() {
    // Load existing data from DataStorage
    storage.loadAllData();
    for (Trainer* t : storage.loadTrainers()) { auth.registerTrainer(t); trainerMgr.registerTrainer(t); }
    for (Member* m : storage.loadMembers()) { auth.registerMember(m); memberMgr.registerMember(m); }
    for (Admin* a : storage.loadAdmins()) { auth.registerAdmin(a); }

    // Update ID counters based on loaded data
    if (!storage.loadTrainers().empty()) trainerIdCtr = storage.loadTrainers().back()->getTrainerId() + 1;
    if (!storage.loadMembers().empty()) memberIdCtr = storage.loadMembers().back()->getMemberId() + 1;
    if (!storage.loadAdmins().empty()) adminIdCtr = storage.loadAdmins().back()->getAdminId() + 1;

    // Seed a default trainer if empty
    if (storage.loadTrainers().empty()) {
        Trainer* def = new Trainer(trainerIdCtr++, "Coach Ali", "ali", "ali123");
        auth.registerTrainer(def);
        trainerMgr.registerTrainer(def);
        storage.saveTrainer(def);
    }
}

void GymManagementSystem::registerMemberFlow() {
    string name, uname, pwd, gender, memType;
    float h, w; int age;
    cout << "\n-- Register Member --\n";
    cout << "Name            : "; getValidString(name);
    cout << "Age             : "; getValidInput(age);
    cout << "Gender          : "; getValidString(gender);
    cout << "Height (m)      : "; getValidInput(h);
    cout << "Weight (kg)     : "; getValidInput(w);
    cout << "Membership Type\n  (Basic/Premium): ";
    while(true) {
        getValidString(memType);
        if (memType == "Basic" || memType == "Premium" || memType == "basic" || memType == "premium") {
            break;
        }
        cout << "Invalid. Please enter Basic or Premium: ";
    }

    if (memType == "Premium" || memType == "premium") {
        cout << "\n[PREMIUM] Premium members must pay a Rs. 500 fee.\n";
        float pmt = 0;
        while (pmt < 500) {
            cout << "Enter payment amount (Rs. 500+): ";
            getValidInput(pmt);
            if (pmt < 500) cout << "Amount insufficient.\n";
        }
        cout << "Payment received. Thank you!\n";
    }

    while (true) {
        cout << "Username        : "; cin >> uname;
        if (auth.isUsernameTaken(uname)) {
            cout << "Username '" << uname << "' is already taken. Please choose another.\n";
        } else {
            break;
        }
    }
    cout << "Password        : "; cin >> pwd;

    Member* m = new Member(memberIdCtr++, name, age, gender, h, w, uname, pwd, memType);

    float  bmi  = bmiCalc.calculateBMI(w, h);
    string cat  = bmiCalc.getBMICategory(bmi);
    m->addBMIRecord(bmi);
    workoutMgr.assignWorkoutPlan(m, cat);
    nutritionSvc.assignDietPlan(m, cat);

    auth.registerMember(m);
    memberMgr.registerMember(m);
    storage.saveMember(m);
    for (Admin* a : storage.loadAdmins()) a->addMember(m);

    cout << "\n[OK] Member registered!\n";
    cout << "     BMI: " << std::fixed << std::setprecision(2) << bmi
         << " [" << cat << "]\n";
    cout << "     Workout & Diet plans auto-assigned based on BMI.\n";
}

void GymManagementSystem::registerTrainerFlow() {
    string name, uname, pwd;
    cout << "\n-- Register Trainer --\n";
    cout << "Name     : "; getValidString(name);
    while (true) {
        cout << "Username : "; cin >> uname;
        if (auth.isUsernameTaken(uname)) {
            cout << "Username '" << uname << "' is already taken. Please choose another.\n";
        } else {
            break;
        }
    }
    cout << "Password : "; cin >> pwd;

    Trainer* t = new Trainer(trainerIdCtr++, name, uname, pwd);
    auth.registerTrainer(t);
    trainerMgr.registerTrainer(t);
    storage.saveTrainer(t);
    for (Admin* a : storage.loadAdmins()) a->addTrainer(t);

    cout << "[OK] Trainer registered!\n";
}

void GymManagementSystem::registerAdminFlow() {
    string name, uname, pwd;
    cout << "\n-- Register Admin --\n";
    cout << "Name     : "; getValidString(name);
    while (true) {
        cout << "Username : "; cin >> uname;
        if (auth.isUsernameTaken(uname)) {
            cout << "Username '" << uname << "' is already taken. Please choose another.\n";
        } else {
            break;
        }
    }
    cout << "Password : "; cin >> pwd;

    Admin* a = new Admin(adminIdCtr++, name, uname, pwd);
    auth.registerAdmin(a);   // auto-populates admin's member + trainer lists
    storage.saveAdmin(a);

    cout << "[OK] Admin registered!\n";
}

void GymManagementSystem::loginFlow() {
    string uname, pwd;
    cout << "\n-- Login --\n";
    cout << "Username : "; cin >> uname;
    cout << "Password : "; cin >> pwd;

    User* user = auth.login(uname, pwd);
    if (!user) { cout << "[FAIL] Invalid credentials.\n"; return; }

    cout << "[OK] Welcome " << user->getUsername()
         << "! Role: " << user->getRole() << "\n";

    if (user->getRole() == "Member") {
        Member* mem = dynamic_cast<Member*>(user);
        if (mem) mem->setAvailableTrainers(trainerMgr.getAllTrainers());
    }

    user->showDashboard();
}

void GymManagementSystem::run() {
    int ch;
    do {
        cout << "\n====================================\n";
        cout <<   "     GYM MANAGEMENT SYSTEM v2.0    \n";
        cout <<   "====================================\n";
        cout << "  1. Register Member\n";
        cout << "  2. Register Trainer\n";
        cout << "  3. Register Admin\n";
        cout << "  4. Login\n";
        cout << "  5. Exit\n";
        cout << "Choice: "; getValidInput(ch);
        switch (ch) {
            case 1: registerMemberFlow();  break;
            case 2: registerTrainerFlow(); break;
            case 3: registerAdminFlow();   break;
            case 4: loginFlow();           break;
            case 5: cout << "Goodbye!\n"; storage.saveAllData(); break;
            default: cout << "Invalid option.\n";
        }
    } while (ch != 5);
}
