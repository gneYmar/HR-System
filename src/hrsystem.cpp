#include "HRSystem.h"
#include <thread> // For sleep
#include <chrono>

// Platform-specific screen clearing
void clearScreen() {
    #ifdef _WIN32
    system("cls");
    #else
    system("clear");
    #endif
}

// Helper for colored output (Windows specific, harmless elsewhere)
void printColor(const std::string& text, int colorCode) {
    #ifdef _WIN32
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(h, colorCode);
    std::cout << text << std::endl;
    SetConsoleTextAttribute(h, 7); // Reset to white
    #else
    std::cout << text << std::endl;
    #endif
}

void loadingScreen() {
    std::cout << "\nProcessing ";
    for (int i = 0; i < 10; i++) {
        std::cout << ".";
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
    std::cout << "\n";
}

// Constructor
HRSystem::HRSystem(int size) {
    m_employeelist = new Employee*[size];
    m_emp_size = size;
    m_emp_count = -1; // Start at -1, increment before adding
}

// Destructor
HRSystem::~HRSystem() {
    for (int i = 0; i <= m_emp_count; i++) {
        delete m_employeelist[i];
    }
    delete[] m_employeelist;
}

void HRSystem::addEmployee() {
    int type;
    printColor("\n--- Add New Employee ---", 6);
    printColor("1. Salaried", 6);
    printColor("2. Hourly", 6);
    printColor("3. Commission", 6);
    printColor("4. Manager", 6);
    std::cout << "Enter Type: ";
    std::cin >> type;

    clearScreen();

    // Create specific employee type based on input
    switch (type) {
    case 1:
        m_employeelist[++m_emp_count] = new SalariedEmployee();
        break;
    case 2:
        m_employeelist[++m_emp_count] = new HourlyEmployee();
        break;
    case 3:
        m_employeelist[++m_emp_count] = new CommissionEmployee();
        break;
    case 4:
        m_employeelist[++m_emp_count] = new ManagerEmployee();
        break;
    default:
        std::cout << "Invalid choice!\n";
        return;
    }

    m_employeelist[m_emp_count]->getData();
}

void HRSystem::calcTotalPayroll() {
    double total = 0.0;
    for (int i = 0; i <= m_emp_count; i++) {
        total += m_employeelist[i]->getSalary() + m_employeelist[i]->calcTotalBenefits();
    }

    clearScreen();
    std::cout << "\n========================\n";
    std::cout << "Total Payroll: " << total << "\n";
    std::cout << "========================\n";

    std::cout << "\n0. Return back\n";
    int choice;
    std::cin >> choice;
}

void HRSystem::showAll() {
    std::cout << "\n--- Employee List ---\n";
    for (int i = 0; i <= m_emp_count; i++) {
        std::cout << m_employeelist[i]->displayDetails();
        std::cout << "\n----------------------\n";
    }

    std::cout << "\n0. Return back\n";
    int choice;
    std::cin >> choice;
    if (choice == 0) clearScreen();
}

void HRSystem::editEmployee() {
    int edit_id;
    std::cout << "\nEnter ID to Edit: ";
    std::cin >> edit_id;

    clearScreen();

    int index = findById(edit_id);
    if (index != -1) {
        m_employeelist[index]->editData();
        loadingScreen();
        printColor("Edit Successful!", 2);
    } else {
        printColor("Employee Not Found!", 4);
    }
    std::this_thread::sleep_for(std::chrono::seconds(1));
    clearScreen();
}

void HRSystem::delEmployee() {
    int del_id;
    std::cout << "\nEnter ID to Delete: ";
    std::cin >> del_id;

    clearScreen();

    int index = findById(del_id);
    if (index != -1) {
        // Free memory of the employee being deleted
        delete m_employeelist[index];

        // Logic to shift array or swap last element
        if (index == m_emp_count) {
            // Deleting the last element
            m_emp_count--;
        } else {
            // Replace deleted element with the last one to keep array compact
            m_employeelist[index] = m_employeelist[m_emp_count];
            m_emp_count--;
        }

        loadingScreen();
        printColor("Deleted Successfully!", 4);
    } else {
        printColor("Employee Not Found!", 4);
    }

    std::this_thread::sleep_for(std::chrono::seconds(1));
    clearScreen();
}

int HRSystem::findById(unsigned int emp_id) {
    for (int i = 0; i <= m_emp_count; i++) {
        if (m_employeelist[i]->getEmployeeId() == emp_id) {
            return i;
        }
    }
    return -1;
}

void HRSystem::searchById(int id) {
    int found = 0;
    std::cout << "\n--- Search Results ---\n";

    int index = findById(id);
    if (index != -1) {
        std::cout << m_employeelist[index]->displayDetails();
        found++;
    }

    if (found == 0) {
        printColor("No Employee Found!", 4);
    }

    std::cout << "\n0. Return back\n";
    int c; std::cin >> c;
    if(c == 0) clearScreen();
}

void HRSystem::searchByName(std::string name) {
    int found = 0;
    std::cout << "\n--- Search Results ---\n";
    for (int i = 0; i <= m_emp_count; i++) {
        if (m_employeelist[i]->getEmployeeName() == name) {
            std::cout << m_employeelist[i]->displayDetails();
            found++;
        }
    }

    if (found == 0) printColor("No Employee Found!", 4);

    std::cout << "\n0. Return back\n";
    int c; std::cin >> c;
    if(c == 0) clearScreen();
}

void HRSystem::searchByPhone(std::string phone) {
    int found = 0;
    std::cout << "\n--- Search Results ---\n";
    for (int i = 0; i <= m_emp_count; i++) {
        if (m_employeelist[i]->getEmployeePhone() == phone) {
            std::cout << m_employeelist[i]->displayDetails();
            found++;
        }
    }
    if (found == 0) printColor("No Employee Found!", 4);

    std::cout << "\n0. Return back\n";
    int c; std::cin >> c;
    if(c == 0) clearScreen();
}

void HRSystem::searchByEmail(std::string email) {
    int found = 0;
    std::cout << "\n--- Search Results ---\n";
    for (int i = 0; i <= m_emp_count; i++) {
        if (m_employeelist[i]->getEmployeeEmail() == email) {
            std::cout << m_employeelist[i]->displayDetails();
            found++;
        }
    }
    if (found == 0) printColor("No Employee Found!", 4);

    std::cout << "\n0. Return back\n";
    int c; std::cin >> c;
    if(c == 0) clearScreen();
}

bool HRSystem::assignDepartmentToEmployee(unsigned int emp_id, Department* dep) {
    int index = findById(emp_id);
    if (index == -1) return false;

    m_employeelist[index]->setDepartment(dep);
    return true;
}
