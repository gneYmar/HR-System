#ifndef COMMISSIONEMPLOYEE_H
#define COMMISSIONEMPLOYEE_H

#include "Employee.h"

/**
 * @class CommissionEmployee
 * @brief Employee paid based on a percentage of sales (target * rate).
 */
class CommissionEmployee : public Employee {
public:
    CommissionEmployee();
    CommissionEmployee(double target, double rate);
    virtual ~CommissionEmployee();

    virtual double getSalary() override { return m_target * m_rate; }
    virtual void getData() override;
    virtual std::string displayDetails() override;
    virtual void editData() override;

protected:
    double m_target;
    double m_rate;
};

#endif
