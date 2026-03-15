# Gym Management System - Architecture & Design Guide

This document explains the flow of the project, the meaning and purpose behind the folder structure, why specific files exist (`.h` vs `.cpp`), and the software design concepts used throughout the codebase.

---

## 1. Why Separate `.h` (Header) and `.cpp` (Source) Files?

In C++, dividing code into Header (`.h`) and Source (`.cpp`) files is a standard best practice.

*   **`.h` Files (Declarations):** These act as the "Table of Contents" or "Blueprints" for your classes. They tell the compiler *what* functions and variables exist, without actually writing out how they work. This allows different parts of the program to know about a class without needing the full implementation details.
*   **`.cpp` Files (Implementations):** These contain the actual logic (the "how"). They define what the functions declared in the `.h` file actually do.

**Benefits:**
*   **Faster Compilation:** When you change logic in a `.cpp` file, only that file needs to be recompiled. If everything was in one file, the whole project would recompile for a single change.
*   **Encapsulation & Readability:** Other developers can look at the `.h` file and instantly see what a class does, without getting bogged down by hundreds of lines of code.

---

## 2. Project Folder Structure & Responsibilities

The project uses a structured, modular architecture. Instead of having 20 files in one folder, they are grouped by their **responsibility** (following the Single Responsibility Principle).

### `models/` (Data Entities)
Models represent the "Things" or "Nouns" in the system. They hold data and have basic behaviors related to that data.
*   **Classes classes:** `User`, `Member`, `Trainer`, `Admin`, `WorkoutPlan`, `DietPlan`, `ProgressTracker`.
*   **Purpose:** To represent real-world entities. For example, a `Trainer` object holds a name and a list of assigned `Member` objects.

### `services/` (Business Logic & Actions)
Services handle specific business operations that don't belong to a single model. They represent the "Verbs" or "Actions".
*   **Examples:** `AuthService` (handles login and registration logic), `StatisticsService` (calculates averages and totals across the system), `NutritionService` (generates diet plans).
*   **Purpose:** To keep complex logic out of the UI/Controllers and Models. For instance, rather than a `User` authenticating itself, the `AuthService` handles authentication securely.

### `managers/` (Data Collections & Delegation)
Managers oversee collections of entities and provide high-level operations for those collections.
*   **Examples:** `MemberManager`, `TrainerManager`.
*   **Purpose:** While `AuthService` handles logging people in, `MemberManager` might handle finding a specific member, assigning trainers, and updating member profiles. It "manages" the lifecycle and state of multiple objects.

### `core/` (Utility & System Foundations)
*   **Examples:** `InputValidator`.
*   **Purpose:** Reusable tools that any part of the program can use without depending on specific business logic.

---

## 3. Project Flow (How it all connects)

Here is the step-by-step execution flow of the application when you run it:

1.  **Start (`main.cpp`)**: The application entry point. It creates an instance of `GymManagementSystem` and calls its `run()` method.
2.  **System Initialization (`GymManagementSystem.cpp`)**: 
    *   This is the central "hub". 
    *   It creates instances of the required services (like `AuthService`).
    *   It seeds the system with initial data (like an Admin user) so you can actually log in.
3.  **Authentication Loop**:
    *   The `run()` method enters an infinite loop showing the Main Menu (Login, Register, Exit).
    *   If a user tries to log in, it passes the username and password to `AuthService`.
4.  **Role-Based Dashboards**:
    *   `AuthService` checks the credentials against its lists of users.
    *   If successful, it returns a pointer to the generic `User` object (an example of Polymorphism!).
    *   The system then calls `user->showDashboard()`. Because of polymorphism, if the user is a Member, the member dashboard is shown. If an Admin, the admin dashboard is shown.
5.  **Performing Actions**:
    *   From the dashboard, a `Trainer` might elect to "Assign Workout". The Trainer model calls methods to interact with a `Member` model and attach a `WorkoutPlan`.
    *   When the user logs out, the flow returns to the main Menu Loop in `GymManagementSystem`.

---

## 4. Object-Oriented Design Concepts Used

This project heavily utilizes the four pillars of Object-Oriented Programming (OOP) and modern design patterns:

### A. Inheritance
*   **How it's used:** `Member`, `Trainer`, and `Admin` all inherit from the base `User` class.
*   **Why:** They all share common attributes (username, password, role) and methods (`authenticate()`). Inheritance prevents us from copying and pasting this code into all three classes.

### B. Polymorphism
*   **How it's used:** The `User` class has a *pure virtual function* `virtual void showDashboard() = 0;`. Each subclass (`Admin`, `Member`, `Trainer`) provides its own specific implementation of `showDashboard()`.
*   **Why:** The `GymManagementSystem` doesn't need to know *what* type of user is logged in. It just calls `currentUser->showDashboard();`. At runtime, C++ figures out which specific dashboard menu to display based on the actual object type.

### C. Encapsulation
*   **How it's used:** All class attributes (like `password`, `trainerId`, `assignedMembers`) are marked as `private` or `protected`. They can only be accessed or modified via public methods (like `getPassword()` or `addMember()`).
*   **Why:** It protects data from being accidentally changed or corrupted from outside the class. 

### D. Single Responsibility Principle (SRP)
*   **How it's used:** Every class has one specific job. 
    *   `DietPlan` just holds diet data.
    *   `StatisticsService` just calculates stats.
    *   `InputValidator` just checks if terminal input is a valid number.
*   **Why:** It makes the code incredibly easy to maintain. If there is a bug with login, you instantly know to check `AuthService`, not `Member` or `GymManagementSystem`.

### E. Composition / Aggregation
*   **How it's used:** A `Member` doesn't *inherit* from `WorkoutPlan`; it *contains* a pointer to a `WorkoutPlan`. Similarly, `GymManagementSystem` contains the `AuthService`.
*   **Why:** This models "has-a" relationships vs "is-a" relationships. A member *is a* User, but a member *has a* workout plan. Note that we store pointers (`Trainer*`, `Member*`) so that multiple systems can reference the exact same object in memory without duplicating it.

---
*Created automatically to explain the Gym Management System architecture.*
