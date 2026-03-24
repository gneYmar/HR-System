#include "Employee.h"
#include "Department.h"
#include "Benefit.h"
#include "DentalBenefit.h"
#include "HealthBenefit.h"

// Constructor
Employee::Employee() {
    m_emp_id = 1201;
    m_emp_name = "New Employee";
    m_emp_phone = "01000000000";
    m_emp_email = "email@example.com";
    m_emp_job = "Unassigned";
    m_department = nullptr;
    m_ben_count = -1; // -1 indicates empty list

    // Initialize pointer array to nullptr for safety
    for(int i = 0; i < 10; i++) {
        m_benefitlist[i] = nullptr;
    }
}

// Virtual Destructor
// Important: Must clean up dynamically allocated benefit objects
Employee::~Employee() {
    for(int i = 0; i <= m_ben_count; ++i) {
        delete m_benefitlist[i];
        m_benefitlist[i] = nullptr;
    }
}

void Employee::getData() {
    std::cout << "\n_______________________________________________\n";
    std::cout << "Enter ID: ";
    std::cin >> m_emp_id;

    std::cin.ignore(); // Clear buffer before string input
    std::cout << "Enter Name: ";
    std::getline(std::cin, m_emp_name);

    std::cout << "Enter Email: ";
    std::getline(std::cin, m_emp_email);

    std::cout << "Enter Phone: ";
    std::getline(std::cin, m_emp_phone);

    std::cout << "Gender (0.Male, 1.Female): ";
    std::cin >> m_genderChoice;

    if (m_genderChoice == 0)
        m_emp_gender = "Male";
    else if (m_genderChoice == 1)
        m_emp_gender = "Female";
    else
        m_emp_gender = "Unknown";
}

void Employee::addBenefit(int choiceOption) {
    int c = choiceOption;

    // If called from child class with 3, ask user if they want benefits
    if (c == 3) {
        std::cout << "\nDoes [" << m_emp_name << "] have benefits? (1.Yes, 2.No): ";
        std::cin >> c;
    }

    if (c == 2) return; // User selected No

    system("cls"); // Note: 'cls' is Windows specific
    int count = 0;
    std::cout << "How many benefits to add? ";
    std::cin >> count;

    for (int i = 0; i < count; i++) {
        if (m_ben_count >= 9) { // Array bounds check (0 to 9)
            std::cout << "\nError: Maximum benefit limit reached (10).\n";
            return;
        }

        int type;
        std::cout << "\nBenefit Type " << (i + 1) << " (1.Dental, 2.Health): ";
        std::cin >> type;

        bool validChoice = true;
        switch (type) {
            case 1:
                m_benefitlist[++m_ben_count] = new DentalBenefit();
                break;
            case 2:
                m_benefitlist[++m_ben_count] = new HealthBenefit();
                break;
            default:
                validChoice = false;
                std::cout << "Invalid choice.\n";
                break;
        }

        if (validChoice) {
            m_benefitlist[m_ben_count]->getData();
        }
        std::cout << "     --------------   \n";
    }
}

std::string Employee::displayDetails() {
    std::ostringstream details;
    details << "ID : " << m_emp_id << "\n"
            << "Name : " << m_emp_name << "\n"
            << "Email : " << m_emp_email << "\n"
            << "Phone : " << m_emp_phone << "\n"
            << "Job : " << m_emp_job << "\n"
            << "Gender : " << m_emp_gender << "\n";

    if (m_department != nullptr)
        details << "Department : " << m_department->getName() << "\n";

    if (m_ben_count != -1) {
        details << "Benefit list: \n";
        for (int i = 0; i <= m_ben_count; i++) {
            details << m_benefitlist[i]->displayBenefit();
        }
    }
    return details.str();
}

void Employee::delBenefit() {
    // Free memory for existing benefits
    for (int i = 0; i <= m_ben_count; ++i) {
        delete m_benefitlist[i];
        m_benefitlist[i] = nullptr;
    }
    m_ben_count = -1;
}

void Employee::editBenefit() {
    int c;
    std::cout << "\nEdit Benefits for [" << m_emp_name << "]? (1.Yes, 2.No): ";
    std::cin >> c;

    if (c == 2) {
        Employee::delBenefit(); // Clear benefits
    } else {
        Employee::addBenefit(1); // Add new benefits
    }
}

double Employee::calcTotalBenefits() {
    double total = 0.0;
    for (int i = 0; i <= m_ben_count; i++) {
        total += m_benefitlist[i]->calculateBenefit();
    }
    return total;
}
