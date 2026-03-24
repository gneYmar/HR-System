#include "HourlyEmployee.h"

HourlyEmployee::HourlyEmployee() : m_hoursWorked(0.0), m_rate(0.0) {}

HourlyEmployee::HourlyEmployee(double hours, double rate)
    : m_hoursWorked(hours), m_rate(rate) {}

HourlyEmployee::~HourlyEmployee() {}

void HourlyEmployee::getData() {
    m_emp_job = "Hourly";
    std::cout << "\n\tAdd New " << m_emp_job << " Employee :) \n\n";
    Employee::getData();

    std::cout << "\nEnter The Hourly Rate: ";
    std::cin >> m_rate;
    std::cout << "Enter Hours Worked: ";
    std::cin >> m_hoursWorked;

    Employee::addBenefit(3);
    std::cout << "\n_________________________________________\n";
}

void HourlyEmployee::editData() {
    std::cout << "\n\tEdit " << m_emp_name << " Employee \n\n";
    Employee::getData();

    std::cout << "Enter The Hourly Rate: ";
    std::cin >> m_rate;
    std::cout << "Enter Hours Worked: ";
    std::cin >> m_hoursWorked;

    Employee::editBenefit();
    std::cout << "\n_________________________________________\n";
}

std::string HourlyEmployee::displayDetails() {
    return Employee::displayDetails() +
           "Hours Worked : " + std::to_string(m_hoursWorked) + "\n"
           "Rate : " + std::to_string(m_rate) + "\n";
}
