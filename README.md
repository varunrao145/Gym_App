# 🏋️ Gym Management System

![C++](https://img.shields.io/badge/Language-C++-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![Build](https://img.shields.io/badge/Build-Passed-success?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-In--Development-orange?style=for-the-badge)

A robust, object-oriented Gym Management System built with C++. This application handles everything from user authentication and role-based access to personalized workout and diet planning.

---

## 🚀 Overview

The Gym Management System is designed to streamline the operations of a modern fitness center. It provides distinct interfaces for **Admins**, **Trainers**, and **Members**, ensuring a seamless experience for all users. The project emphasizes clean code, modular architecture, and the core principles of Object-Oriented Programming (OOP).

## ✨ Key Features

### 👤 User Roles & Dashboards
-   **Admin:** Manage trainers and members, oversee system-wide statistics, and handle administrative configurations.
-   **Trainer:** Create and assign personalized workout and diet plans to members, and track their progress.
-   **Member:** View assigned workout/diet plans, track personal fitness progress, calculate BMI, and update profiles.

### 🛠️ Core Functionality
-   **Authentication System:** Secure login and registration with session management.
-   **Plan Management:** Dynamic generation and assignment of `WorkoutPlan` and `DietPlan`.
-   **Progress Tracking:** Log and visualize fitness milestones through the `ProgressTracker`.
-   **Statistics Service:** Real-time data analysis for admins to monitor gym performance.
-   **Input Validation:** Robust error handling to ensure data integrity during terminal interactions.

---

## 🏗️ Architecture & Design

The project follows a modular directory structure to ensure high maintainability and scalability:

-   **`models/` (Data Entities):** Represents the core "nouns" of the system (e.g., `User`, `Member`, `WorkoutPlan`).
-   **`services/` (Business Logic):** Handles complex operations (e.g., `AuthService`, `NutritionService`, `BMICalculator`).
-   **`managers/` (Data Orchestration):** Manages collections and lifecycles of entities (e.g., `MemberManager`).
-   **`core/` (System Foundation):** The heart of the application, including `GymManagementSystem` and utility tools.

### 🧩 OOP Principles in Action
-   **Inheritance:** `Member`, `Trainer`, and `Admin` extend the base `User` class.
-   **Polymorphism:** Pure virtual functions like `showDashboard()` allow dynamic menu display based on user role.
-   **Encapsulation:** Strict use of private attributes and public getters/setters.
-   **Single Responsibility:** Each class has one specific job (e.g., `InputValidator` only handles input).

---

## 💻 Tech Stack
-   **Language:** C++17 or higher
-   **Compiler:** GCC / MinGW (g++)
-   **Build System:** Makefile / Batch script

---

## 📥 Getting Started

### Prerequisites
Ensure you have a C++ compiler (like `g++`) installed on your system.

### Installation
1.  Clone the repository:
    ```bash
    git clone https://github.com/yourusername/Gym_App.git
    cd Gym_App
    ```

### Building the Project
You can build the project using the provided `Makefile` or the Windows batch script.

**Using Makefile:**
```bash
make
```

**Using Build Script (Windows):**
```powershell
.\build.bat
```

### Running the App
Once compiled, run the executable:
```bash
.\gym_app.exe
```

---

## 📜 Documentation
For a detailed breakdown of the internal architecture, please refer to:
👉 [ARCHITECTURE_AND_DESIGN.md](./ARCHITECTURE_AND_DESIGN.md)

---

Developed with ❤️ for Fitness Enthusiasts.
