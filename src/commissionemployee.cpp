#include "CommissionEmployee.h"

CommissionEmployee::CommissionEmployee() : m_target(0.0), m_rate(0.0) {}

CommissionEmployee::CommissionEmployee(double target, double rate)
    : m_target(target), m_rate(rate) {}

CommissionEmployee::~CommissionEmployee() {}

void CommissionEmployee::getData() {
    m_emp_job = "Commission";
    std::cout << "\n\tAdd New " << m_emp_job << " Employee :) \n\n";
    Employee::getData(); // Call base class input

    std::cout << "\nEnter The Target Sales: ";
    std::cin >> m_target;
    std::cout << "Enter The Commission Rate: ";
    std::cin >> m_rate;

    Employee::addBenefit(3); // Ask for benefits
    std::cout << "\n_________________________________________\n";
}

void CommissionEmployee::editData() {
    std::cout << "\n\tEdit " << m_emp_name << " Employee \n\n";
    Employee::getData();

    std::cout << "Enter The Target Sales: ";
    std::cin >> m_target;
    std::cout << "Enter The Commission Rate: ";
    std::cin >> m_rate;

    Employee::editBenefit();
    std::cout << "\n_________________________________________\n";
}

std::string CommissionEmployee::displayDetails() {
    return Employee::displayDetails() +
           "Target : " + std::to_string(m_target) + "\n"
           "Rate : " + std::to_string(m_rate) + "\n";
}
