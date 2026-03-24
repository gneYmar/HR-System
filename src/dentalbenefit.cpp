#include "DentalBenefit.h"

DentalBenefit::DentalBenefit() : m_info("None") {}

DentalBenefit::DentalBenefit(std::string info) : m_info(info) {}

DentalBenefit::~DentalBenefit() {}

void DentalBenefit::getData() {
    Benefit::getData(); // Gets plan type and amount

    std::cout << "Enter Additional Information: ";
    std::cin.ignore();
    std::getline(std::cin, m_info);
}

std::string DentalBenefit::displayBenefit() {
    return Benefit::displayBenefit() +
           "\tInfo : " + m_info + "\n";
}
