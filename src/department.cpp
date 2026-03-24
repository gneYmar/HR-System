#include "Department.h"

// Windows specific color handle
#ifdef _WIN32
#include <windows.h>
HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
#else
// Placeholder for non-Windows systems
void SetConsoleTextAttribute(void* h, int c) {}
void* h = nullptr;
#endif

Department::Department() : m_id(0), m_name("") {}

Department::Department(std::string name, unsigned int id)
    : m_id(id), m_name(name) {}

Department::~Department() {}

void Department::read() {
    #ifdef _WIN32
    SetConsoleTextAttribute(h, 3); // Cyan color
    #endif

    std::cout << "\n_____________________________\n";
    std::cout << "Enter ID: ";
    std::cin >> m_id;

    std::cout << "\nEnter Name: ";
    std::cin.ignore();
    std::getline(std::cin, m_name);

    std::cout << "\n______________________________\n";
}

void Department::print() {
    std::cout << m_id << ":\t" << m_name << "\n";
    std::cout << "----------------------\n";
}
