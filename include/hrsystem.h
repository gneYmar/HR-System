#ifndef HRSYSTEM_H
#define HRSYSTEM_H

#include "Employee.h" // Base class
#include "HourlyEmployee.h"
#include "SalariedEmployee.h"
#include "ManagerEmployee.h"
#include "CommissionEmployee.h"
#include "Department.h"

/**
 * @class HRSystem
 * @brief Manages the collection of employees and departments.
 *
 * Handles adding, editing, deleting, and searching employees.
 */
class HRSystem {
public:
    HRSystem(int size = 50);
    virtual ~HRSystem();

    void calcTotalPayroll();
    void addEmployee();
    void editEmployee();
    void delEmployee();
    void showAll(); // Renamed from ShowAll

    void searchById(int id);
    void searchByName(std::string name);
    void searchByPhone(std::string phone);
    void searchByEmail(std::string email);

    bool assignDepartmentToEmployee(unsigned int emp_id, Department* dep);
    int findById(unsigned int emp_id);
    int getCount() const { return m_emp_count; }

private:
    Employee** m_employeelist; // Array of pointers to Employee
    int m_emp_count;           // Current number of employees
    unsigned int m_emp_size;   // Maximum capacity
};

#endif
