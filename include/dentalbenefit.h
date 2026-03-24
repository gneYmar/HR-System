#ifndef DENTALBENEFIT_H
#define DENTALBENEFIT_H

#include "Benefit.h"

/**
 * @class DentalBenefit
 * @brief Specific benefit for dental coverage.
 *
 * Calculates benefit as 10% of the amount.
 */
class DentalBenefit : public Benefit {
public:
    DentalBenefit();
    DentalBenefit(std::string info);
    virtual ~DentalBenefit();

    virtual void getData() override;
    virtual std::string displayBenefit() override;
    virtual double calculateBenefit() override { return m_amount * 0.1; }

protected:
    std::string m_info;
};

#endif
