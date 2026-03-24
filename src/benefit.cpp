#include "Benefit.h"

Benefit::Benefit() : m_planType("Unknown"), m_amount(0.0) {}

Benefit::Benefit(std::string pT, double amt) : m_planType(pT), m_amount(amt) {}

Benefit::~Benefit() {}

void Benefit::getData() {
    std::cout << "Enter Plan Type: ";
    std::cin.ignore(); // Clear buffer before string input
    std::getline(std::cin, m_planType);

    std::cout << "Enter Amount: ";
    std::cin >> m_amount;
}

std::string Benefit::displayBenefit() {
    return "\tPlan Type : " + m_planType + "\n" +
           "\tAmount : " + std::to_string(m_amount) + "\n";
}
