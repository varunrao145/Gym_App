# 🏗️ Gym Management System - Architecture & Design

This document outlines the technical architecture, design patterns, and system flow of the Gym Management System. It serves as a guide for developers to understand how the various components interact.

---

## 📂 1. Modular Layered Architecture

The project is organized into distinct layers to enforce the **Separation of Concerns**. Each folder has a specific responsibility:

### 🏙️ Models Layer (`models/`)
*Represent the core data entities (Nouns).*
- **Purpose:** Objects that hold state and basic logic related to that state.
- **Key Entities:** `Member`, `Trainer`, `Admin` (inheriting from `User`), `WorkoutPlan`, `DietPlan`, `ProgressTracker`.
- **Note:** Models are decoupled from the UI and business logic where possible.

### ⚙️ Services Layer (`services/`)
*Logic-heavy operations (Verbs).*
- **Purpose:** Stateless logic that handles complex calculations or cross-cutting concerns.
- **Key Services:** 
    - `AuthService`: Handles encryption (if any), credential validation, and session creation.
    - `StatisticsService`: Aggregates data across all members for reporting.
    - `DataStorage`: Handles persistence, ensuring data is saved/loaded from disk.
    - `BMICalculator`: Utility for fitness-related calculations.

### 🛂 Managers Layer (`managers/`)
*The "Brain" of the operations.*
- **Purpose:** Orchestrates the lifecycle of models and delegates complex logic to services.
- **Key Managers:** `MemberManager`, `TrainerManager`, `WorkoutManager`.
- **Function:** For example, when a trainer assigns a workout, the `WorkoutManager` validates the request, creates the `WorkoutPlan` model, and uses `DataStorage` to persist the change.

### 🏛️ Core Layer (`core/`)
*System Runtime and Utilities.*
- **`GymManagementSystem`**: The central controller that initializes all layers and manages the main application loop.
- **Utility Tools**: `InputValidator` for handling raw terminal I/O safely.

---

## 🔄 2. System Flow

The application follows a request-response cycle driven by the user's role:

1.  **Bootstrapping**: `main.cpp` instantiates the `GymManagementSystem`.
2.  **Dependency Injection**: The core system initializes services and managers, passing references where needed.
3.  **The Portal**: The user is presented with the `AuthService` interface.
4.  **Polymorphic Execution**: Upon successful login, the system receives a `User*`. It calls `currentUser->showDashboard()`.
    - If it's a `Member`, the vtable redirects to `Member::showDashboard()`.
    - If it's an `Admin`, it redirects to `Admin::showDashboard()`.
5.  **State Persistence**: Any action that modifies data (adding a member, recording progress) triggers a call to `DataStorage::saveAllData()`.

---

## 💎 3. Design Patterns & OOP Concepts

### 🧬 Inheritance & Polymorphism (Class Hierarchy)
We use a standard inheritance tree for users to minimize code duplication:

```mermaid
classDiagram
    class User {
        <<Abstract>>
        #string username
        #string password
        +showDashboard()* 
    }
    class Member {
        -double bmi
        +showDashboard()
    }
    class Trainer {
        -vector~Member*~ students
        +showDashboard()
    }
    class Admin {
        +showDashboard()
    }
    User <|-- Member
    User <|-- Trainer
    User <|-- Admin
```

### 🛡️ Encapsulation
- All member variables are `private` or `protected`.
- Mutation is only possible through explicit `setters` which can include validation logic (e.g., ensuring a weight value isn't negative).

### 🤝 Dependency Management
The `GymManagementSystem` acts as a **Singleton-like orchestrator**. It contains the instances of managers and services, ensuring that data is synchronized across the entire application without needing global variables.

---

## 💾 4. Data Persistence Strategy

The system uses a file-based storage mechanism implemented in the `DataStorage` service.
- **Load on Startup:** All serialized data is hydrated into memory (vectors of pointers) during initialization.
- **Save on Exit/Change:** The system flushes in-memory objects back to disk to ensure no data loss between sessions.
- **Pointer Management:** Objects are allocated on the heap; the `DataStorage` class is responsible for the lifecycle and potential cleanup to avoid memory leaks.

---
*Last Updated: March 2026*
