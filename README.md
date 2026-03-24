<div align="center">

# 💼 HR-System

<p align="center">
  <img src="https://img.shields.io/badge/Language-C%2B%2B17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white" />
  <img src="https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows&logoColor=white" />
  <img src="https://img.shields.io/badge/IDE-Code%3A%3ABlocks-2A9D8F?style=for-the-badge" />
  <img src="https://img.shields.io/badge/Status-Complete-2ecc71?style=for-the-badge" />
  <img src="https://img.shields.io/badge/License-MIT-yellow?style=for-the-badge" />
</p>

<p align="center">
  <strong>A comprehensive, console-based Human Resource Management System developed in C++.</strong><br/>
  Enterprise-level application designed to digitize and streamline the administrative operations of organizations.
</p>

<p align="center">
  <a href="#-about-the-project">About</a> •
  <a href="#-key-features">Features</a> •
  <a href="#-oop-concepts-used">OOP Concepts</a> •
  <a href="#-getting-started">Getting Started</a> •
  <a href="#-project-structure">Structure</a> •
  <a href="#-usage">Usage</a>
</p>

</div>

---

## 📖 About The Project

The **HR-System** is more than just a simple database application — it is a complete solution designed to address the challenges of manual record-keeping in human resources. In traditional settings, managing employee records, payroll, and departmental structures involves cumbersome paperwork and is prone to human error. This project eliminates those inefficiencies by providing a **centralized digital platform**.

By leveraging advanced **Object-Oriented Programming (OOP)** principles, the system provides a robust, scalable, and user-friendly interface for managing complex data relationships between employees, departments, and benefits.

### 🎯 Core Objectives

| Objective | Description |
|:---|:---|
| 🗂️ **Centralized Data Management** | Consolidating all employee and department records into a unified system to ensure data consistency and easy access. |
| ⚡ **Operational Efficiency** | Reducing the time and effort required to perform administrative tasks such as calculating payroll or assigning benefits. |
| 🔒 **Data Integrity** | Implementing strict type checking and validation to ensure that employee data remains consistent and valid throughout the system's lifecycle. |
| 🖥️ **User Experience** | Designing an intuitive, colored console interface that minimizes the learning curve for administrative staff. |

### 🔧 Problem Solving

This system addresses several critical pain points:

> 🧮 **Complex Payroll Calculation** — Automates salary calculations for different employee types *(Hourly, Commission, Salaried, Manager)*, eliminating manual math errors.

> 🏥 **Benefit Management** — Dynamically allocates and calculates the cost of various benefits *(Health, Dental)* for employees.

> 🏢 **Organizational Structure** — Allows for the creation of departments and the assignment of employees, creating a clear hierarchical structure.

---

## 🚀 Key Features

### 🏢 1. Department Management
> The backbone of the organizational structure.

| Feature | Description |
|:---|:---|
| **Lifecycle Management** | Full **CRUD** *(Create, Read, Update, Delete)* capabilities for departments. |
| **Association** | Dynamically assign employees to specific departments to organize the workforce effectively. |
| **Visualization** | View a comprehensive list of all departments and their associated members. |

---

### 👥 2. Advanced Employee Management
> A sophisticated polymorphic system that handles different types of employees using inheritance.

| Employee Type | Payroll Logic |
|:---|:---|
| 🧑‍💼 `SalariedEmployee` | Manage fixed-salary staff. |
| ⏰ `HourlyEmployee` | Track hours worked and apply hourly rates: `Salary = Hours × Rate`. |
| 💹 `CommissionEmployee` | Calculate salary based on sales targets and commission rates. |
| 👔 `ManagerEmployee` | Handle high-level staff with base salary plus bonuses. |

- ✅ **Automated Payroll** — Salary calculations are automatically handled based on the specific logic of each employee type.
- ✅ **Benefit Assignment** — Assign multiple benefits to any employee dynamically.

---

### 🏥 3. Benefit System
> Tools to manage employee compensation packages.

| Benefit Type | Coverage | Cost Calculation |
|:---|:---|:---|
| 💊 **Health Benefit** | Includes detailed coverage info | **20%** of the benefit amount |
| 🦷 **Dental Benefit** | Includes dental plan info | **10%** of the benefit amount |

- ✅ **Dynamic Allocation** — Add or remove benefits from employees at runtime.

---

### 🔍 4. Search & Reporting
> A powerful suite of tools to retrieve information instantly.

- **Multi-Criteria Search** — Locate employees by `ID`, `Name`, `Phone`, or `Email`.
- **Total Payroll Report** — View the total financial liability of the organization, including base salaries and benefit costs.

---

### 🎨 5. User Experience (UI/UX)
> A focus on usability within the console environment.

- **Colored Interface** — Utilizes `windows.h` API to render colorful menus and headers, improving readability.
- **Visual Feedback** — Animated loading bars and success/error messages provide clear feedback for user actions.

---

## 🏗️ OOP Concepts Used

This project is built on a solid foundation of modern C++ programming practices and **Object-Oriented Design** patterns. The architecture leverages the four pillars of OOP to ensure the codebase is modular, maintainable, and scalable.

---

### 1. 🧬 Inheritance

The project utilizes a strict inheritance hierarchy. The `Employee` class serves as the base class, deriving into `SalariedEmployee`, `HourlyEmployee`, and `CommissionEmployee`. Furthermore, `ManagerEmployee` inherits from `SalariedEmployee`, demonstrating **multi-level inheritance** to reuse logic and reduce code redundancy.
```
Employee (Abstract Base)
├── SalariedEmployee
│   └── ManagerEmployee        ← Multi-level inheritance
├── HourlyEmployee
└── CommissionEmployee
```

---

### 2. 🔄 Polymorphism

Through the use of **virtual functions** and **abstract base classes**, the system achieves dynamic polymorphism.
```cpp
// Pure virtual function defined in base class
virtual double getSalary() const = 0;

// Each derived class overrides with its own logic
double HourlyEmployee::getSalary()    { return hours * rate; }
double ManagerEmployee::getSalary()   { return baseSalary + bonus; }
```

This allows `HRSystem` to store a list of generic `Employee*` pointers and calculate salaries correctly **without knowing the specific object type at compile time**.

---

### 3. 🔲 Abstraction

Abstract classes like `Employee` and `Benefit` define the **contract** for the system. They hide the complex implementation details of salary calculations and benefit processing from the main application logic.
```cpp
// High-level interface — no math exposed
system.addEmployee(emp);
system.calcTotalPayroll();
```

---

### 4. 🛡️ Encapsulation

All class data members are kept `private` or `protected`. Access is strictly controlled through public **getter and setter** methods.
```cpp
private:
    std::string employeeName;
    double salary;

public:
    std::string getEmployeeName() const;
    void setDepartment(Department* dept);
```

This ensures data integrity and prevents unauthorized modification of sensitive employee data.

---

### 5. 🔗 Composition

The system models real-world relationships using **composition**:

- An `Employee` **has a** `Department`
- An `Employee` **has a** list of `Benefits`

This modular design allows for flexible data structures where departments and benefits can exist independently or be linked to employees dynamically.

---

## 🏁 Getting Started

### ✅ Prerequisites

Before you begin, ensure you have the following:

- A **C++ compiler** supporting C++11 or higher
- **Code::Blocks** *(Recommended)*, Visual Studio, or any IDE supporting C++
- **Windows OS** — Required for colored console output via `windows.h`

### 📥 Installation

**Step 1 — Clone the repository**
```bash
git clone https://github.com/YOUR_USERNAME/HR-System.git
cd HR-System
```

**Step 2 — Open the project**

Navigate to the project folder and open `HR-System.cbp` in Code::Blocks, or configure your IDE to include:
- All `.cpp` files from the `src/` folder
- All `.h` files from the `include/` folder

**Step 3 — Build & Run**
```
Compile:  F9  (in Code::Blocks)
Run:      The executable will launch in your terminal
```

---

## 📂 Project Structure

The project follows a modular directory structure, separating header files (`.h`) and source files (`.cpp`) into distinct folders to ensure a clean and scalable codebase.
```
HR-System/
│
├── 📄 main.cpp                     # Application entry point and main menu logic
│
├── 📁 include/                     # Header Files (.h)
│   ├── employee.h                  # Abstract base class for Employees
│   ├── salariedemployee.h          # Salaried employee definition
│   ├── hourlyemployee.h            # Hourly employee definition
│   ├── commissionemployee.h        # Commission employee definition
│   ├── manageremployee.h           # Manager definition (inherits Salaried)
│   ├── department.h                # Department class definition
│   ├── benefit.h                   # Abstract base class for Benefits
│   ├── healthbenefit.h             # Health benefit definition
│   ├── dentalbenefit.h             # Dental benefit definition
│   └── hrsystem.h                  # System management class definition
│
├── 📁 src/                         # Source Files (.cpp)
│   ├── employee.cpp                # Base employee logic
│   ├── salariedemployee.cpp        # Salaried logic implementation
│   ├── hourlyemployee.cpp          # Hourly logic implementation
│   ├── commissionemployee.cpp      # Commission logic implementation
│   ├── manageremployee.cpp         # Manager logic implementation
│   ├── department.cpp              # Department logic
│   ├── benefit.cpp                 # Base benefit logic
│   ├── healthbenefit.cpp           # Health benefit logic
│   ├── dentalbenefit.cpp           # Dental benefit logic
│   └── hrsystem.cpp                # System operations (Add, Delete, Search)
│
├── 📄 README.md                    # Project documentation
└── 📄 .gitignore                   # Git ignore file
```

---

## 🛠️ Usage

Once the application starts, you will be greeted with a colored **Main Menu**.

### 🗺️ Navigation Guide

<details>
<summary><strong>🏢 Department File</strong></summary>
<br/>

1. Create departments first *(e.g., IT, HR, Finance)*.
2. This allows employees to be assigned to specific sectors later.

</details>

<details>
<summary><strong>👤 Employee Management</strong></summary>
<br/>

1. Select **Add Employee**.
2. Choose the contract type: `Salaried` | `Hourly` | `Commission` | `Manager`.
3. Input personal details: **ID**, **Name**, **Email**, **Phone**.
4. The system will immediately prompt to add **Benefits** *(Health / Dental)*.

</details>

<details>
<summary><strong>🔍 Search</strong></summary>
<br/>

Use the search module to find employees by `ID`, `Name`, `Phone`, or `Email`.
Results are displayed with full details including **calculated salary** and **assigned benefits**.

</details>

<details>
<summary><strong>💰 Calculate Total Payroll</strong></summary>
<br/>

Navigate to this option to see the **total financial liability** of the organization — summing all employee salaries and benefit costs.

</details>

---

### 📌 Example Workflow
```
1.  Launch the program
2.  Department File  →  Add Department  →  "Engineering"
3.  Employee Management  →  Add Employee  →  Hourly
4.  Enter Details:   ID: 101  |  Name: John Doe
5.  Enter Rate: 20   |  Hours Worked: 40
6.  Assign Department  →  Select "Engineering"
7.  Add Benefit  →  Health  →  Enter plan details
8.  Calculate Total Payroll
    └── 💵 Result: $800.00 base salary + health benefit cost
```
