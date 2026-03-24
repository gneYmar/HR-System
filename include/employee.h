#ifndef EMPLOYEE_H
#define EMPLOYEE_H

#include <iostream>
#include <string>
#include <sstream>

// Forward declarations
class Department;
class Benefit;

/**
 * @class Employee
 * @brief Abstract base class for all employee types.
 *
 * Contains basic personal information, department association,
 * and a list of benefits. This class cannot be instantiated directly.
 */
class Employee {
public:
    Employee();
    virtual ~Employee();

    // Pure virtual function makes this an abstract class
    virtual double getSalary() = 0;

    // Virtual methods for data management
    virtual void getData();
    virtual std::string displayDetails();
    virtual void editData() = 0;

    // Getters
    unsigned int getEmployeeId() const { return m_emp_id; }
    std::string getEmployeeName() const { return m_emp_name; }
    std::string getEmployeePhone() const { return m_emp_phone; }
    std::string getEmployeeEmail() const { return m_emp_email; }

    // Department management
    void setDepartment(Department* dep) { m_department = dep; }
    Department* getDepartment() const { return m_department; }

    // Benefit management
    virtual void addBenefit(int);
    virtual void editBenefit();
    virtual void delBenefit();
    virtual double calcTotalBenefits();

protected:
    unsigned int m_emp_id;
    unsigned int m_emp_age;
    int m_genderChoice;
    std::string m_emp_gender;
    std::string m_emp_name;
    std::string m_emp_phone;
    std::string m_emp_email;
    std::string m_emp_job;
    Department* m_department;
    Benefit* m_benefitlist[10]; // Fixed size array for benefits
    int m_ben_count;
};

#endif
