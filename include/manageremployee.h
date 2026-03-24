#ifndef MANAGEREMPLOYEE_H
#define MANAGEREMPLOYEE_H

#include "SalariedEmployee.h"

/**
 * @class ManagerEmployee
 * @brief Inherits from SalariedEmployee. Adds a bonus on top of base salary.
 */
class ManagerEmployee : public SalariedEmployee {
public:
    ManagerEmployee();
    ManagerEmployee(double salary, double bonus);
    virtual ~ManagerEmployee();

    virtual void getData() override;
    // Salary calculation includes base salary + bonus
    virtual double getSalary() override { return m_salary + m_bonus; }
    virtual std::string displayDetails() override;
    virtual void editData() override;

    virtual void addMoreBonus(double more) { m_bonus += more; }

protected:
    double m_bonus;
};

#endif
