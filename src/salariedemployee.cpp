#include "SalariedEmployee.h"

SalariedEmployee::SalariedEmployee() : m_salary(0.0) {}

SalariedEmployee::SalariedEmployee(double salary) : m_salary(salary) {}

SalariedEmployee::~SalariedEmployee() {}

void SalariedEmployee::getData() {
    m_emp_job = "Salaried";
    std::cout << "\n\tAdd New " << m_emp_job << " Employee :) \n\n";
    Employee::getData();

    std::cout << "\nEnter the Salary: ";
    std::cin >> m_salary;

    Employee::addBenefit(3);
    std::cout << "\n_________________________________________\n";
}

void SalariedEmployee::editData() {
    std::cout << "\n\tEdit " << m_emp_name << " Employee \n\n";
    Employee::getData();

    std::cout << "Enter the Salary: ";
    std::cin >> m_salary;

    Employee::editBenefit();
    std::cout << "\n_________________________________________\n";
}

std::string SalariedEmployee::displayDetails() {
    return Employee::displayDetails() +
           "Salary : " + std::to_string(m_salary) + "\n";
}
