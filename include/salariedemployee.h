#ifndef SALARIEDEMPLOYEE_H
#define SALARIEDEMPLOYEE_H

#include "Employee.h"

/**
 * @class SalariedEmployee
 * @brief Employee with a fixed weekly/monthly salary regardless of hours.
 */
class SalariedEmployee : public Employee {
public:
    SalariedEmployee();
    SalariedEmployee(double salary);
    virtual ~SalariedEmployee();

    virtual void getData() override;
    virtual double getSalary() override { return m_salary; }
    virtual std::string displayDetails() override;
    virtual void editData() override;

protected:
    double m_salary;
};

#endif
