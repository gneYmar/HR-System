#ifndef HOURLYEMPLOYEE_H
#define HOURLYEMPLOYEE_H

#include "Employee.h"

/**
 * @class HourlyEmployee
 * @brief Employee paid based on hours worked multiplied by an hourly rate.
 */
class HourlyEmployee : public Employee {
public:
    HourlyEmployee();
    HourlyEmployee(double hours, double rate);
    virtual ~HourlyEmployee();

    virtual double getSalary() override { return m_rate * m_hoursWorked; }
    virtual void getData() override;
    virtual std::string displayDetails() override;
    virtual void editData() override;

    // Helper method to add hours
    virtual void addMoreHours(double more) { m_hoursWorked += more; }

protected:
    double m_hoursWorked;
    double m_rate;
};

#endif
