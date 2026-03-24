#include "HealthBenefit.h"

HealthBenefit::HealthBenefit() : m_info("None"), m_coverage("None") {}

HealthBenefit::HealthBenefit(std::string iF, std::string cage)
    : m_info(iF), m_coverage(cage) {}

HealthBenefit::~HealthBenefit() {}

void HealthBenefit::getData() {
    Benefit::getData();

    std::cout << "Enter Information: ";
    std::cin.ignore();
    std::getline(std::cin, m_info);

    std::cout << "Enter Coverage: ";
    std::getline(std::cin, m_coverage);
}

std::string HealthBenefit::displayBenefit() {
    return Benefit::displayBenefit() +
           "\tInfo : " + m_info + "\n" +
           "\tCoverage : " + m_coverage + "\n";
}
