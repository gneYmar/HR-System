#ifndef HEALTHBENEFIT_H
#define HEALTHBENEFIT_H

#include "Benefit.h"

/**
 * @class HealthBenefit
 * @brief Specific benefit for health coverage.
 *
 * Calculates benefit as 20% of the amount.
 */
class HealthBenefit : public Benefit {
public:
    HealthBenefit();
    HealthBenefit(std::string info, std::string coverage);
    virtual ~HealthBenefit();

    virtual void getData() override;
    virtual std::string displayBenefit() override;
    virtual double calculateBenefit() override { return m_amount * 0.2; }

protected:
    std::string m_info;
    std::string m_coverage;
};

#endif
