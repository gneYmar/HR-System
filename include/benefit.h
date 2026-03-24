#ifndef BENEFIT_H
#define BENEFIT_H

#include <iostream>
#include <string>

/**
 * @class Benefit
 * @brief Abstract base class for employee benefits.
 *
 * Derived classes must implement the calculateBenefit method.
 */
class Benefit {
public:
    Benefit();
    Benefit(std::string planType, double amount);
    virtual ~Benefit();

    virtual std::string displayBenefit();
    virtual void getData();

    // Pure virtual function makes this an abstract class
    virtual double calculateBenefit() = 0;

protected:
    std::string m_planType;
    double m_amount;
};

#endif
