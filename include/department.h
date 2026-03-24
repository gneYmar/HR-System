#ifndef DEPARTMENT_H
#define DEPARTMENT_H

#include <iostream>
#include <string>

// Forward declaration for Windows specific types if on Windows
#ifdef _WIN32
#include <windows.h>
#endif

/**
 * @class Department
 * @brief Represents a department within the organization.
 */
class Department {
public:
    Department();
    Department(std::string name, unsigned int id);
    virtual ~Department();

    void read(); // Renamed from Read to follow convention
    void print(); // Renamed from Print

    // Getters
    std::string getName() const { return m_name; }
    unsigned int getID() const { return m_id; }

private:
    unsigned int m_id;
    std::string m_name;
};

#endif
