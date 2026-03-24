#include "ManagerEmployee.h"

ManagerEmployee::ManagerEmployee() : SalariedEmployee(0.0), m_bonus(0.0) {}

ManagerEmployee::ManagerEmployee(double salary, double bonus)
    : SalariedEmployee(salary), m_bonus(bonus) {}

ManagerEmployee::~ManagerEmployee() {}

void ManagerEmployee::getData() {
    m_emp_job = "Manager";
    std::cout << "\n\tAdd New " << m_emp_job << " Employee :) \n\n";
    Employee::getData(); // Get basic info

    std::cout << "\nEnter the Base Salary: ";
    std::cin >> m_salary;
    std::cout << "Enter the Bonus: ";
    std::cin >> m_bonus;

    Employee::addBenefit(3);
    std::cout << "\n_________________________________________\n";
}

void ManagerEmployee::editData() {
    std::cout << "\n\tEdit " << m_emp_name << " Employee \n\n";
    Employee::getData();

    std::cout << "Enter the Base Salary: ";
    std::cin >> m_salary;
    std::cout << "Enter the Bonus: ";
    std::cin >> m_bonus;

    Employee::editBenefit();
    std::cout << "\n_________________________________________\n";
}

std::string ManagerEmployee::displayDetails() {
    return SalariedEmployee::displayDetails() +
           "Bonus : " + std::to_string(m_bonus) + "\n";
}
