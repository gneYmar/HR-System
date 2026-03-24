/**
 * @file main.cpp
 * @brief Entry point for the HR-System application.
 *
 * This file contains the main menu loop and logic for user interaction,
 * delegating tasks to the HRSystem and Department classes.
 */

#include <iostream>
#include <string>
#include <vector>

// Platform-specific headers for console color and sleep
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
// Mock Sleep function for non-Windows systems
void Sleep(int milliseconds) { usleep(milliseconds * 1000); }
#endif

#include "Department.h"
#include "HRSystem.h"

using namespace std;

// --- UI Helper Functions ---

#ifdef _WIN32
HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);

/**
 * @brief Sets the text color in the Windows console.
 * @param color The color code (integer).
 */
void setConsoleColor(int color) {
    SetConsoleTextAttribute(consoleHandle, color);
}
#else
void setConsoleColor(int color) {
    // No-op for non-Windows platforms
}
#endif

/**
 * @brief Prints a message with a specific color.
 */
void printLine(const string& message, bool newLine = true, int colorCode = 7) {
    setConsoleColor(colorCode);
    cout << message << (newLine ? "\n\n" : " ");
    setConsoleColor(7); // Reset to default white
}

/**
 * @brief Pauses execution and optionally clears the screen.
 */
void waitAndClear(int seconds, bool clearScreen = false) {
    Sleep(seconds * 1000);
    if (clearScreen) {
        #ifdef _WIN32
        system("cls");
        #else
        system("clear");
        #endif
    }
}

/**
 * @brief Displays a loading animation.
 */
void showLoadingScreen(int speed = 30) {
    printLine("\nProcessing", false, 2);
    for (int i = 0; i < 10; ++i) {
        Sleep(speed);
        cout << ".";
    }
    cout << endl;
}

void showInvalidChoice() {
    printLine("\nInvalid choice, try again!", true, 4);
}

void showNotFoundError(const string& message) {
    printLine("\n\t\t" + message + "!!\n\n\n\n", true, 4);
    waitAndClear(1, true);
}

// --- Menu Handlers ---

/**
 * @brief Handles the Department sub-menu logic.
 */
void handleDepartmentMenu(Department* departments, int& deptCount, int maxSize) {
    int choice = 1;
    while (choice != 0) {
        printLine("\n  Main Menu -> Department Management\n", true);
        printLine("\t\t1. Add New Department", true, 6);
        printLine("\t\t2. Print All Departments", true, 6);
        printLine("\t\t0. Return back\n", true, 12);
        printLine("Enter your choice : ", false, 3);
        cin >> choice;

        switch (choice) {
            case 1: // Add
                waitAndClear(0, true);
                printLine("\n  Add New Department\n", true);
                if (deptCount < maxSize) {
                    departments[deptCount++].read();
                    showLoadingScreen();
                    printLine("\nDepartment Saved Successfully\n", true, 2);
                    waitAndClear(1, true);
                } else {
                    showNotFoundError("No more room for departments");
                }
                break;

            case 2: // Print
                waitAndClear(0, true);
                if (deptCount > 0) {
                    printLine("_________________________________", true, 8);
                    for (int i = 0; i < deptCount; i++) {
                        departments[i].print();
                    }
                    printLine("_________________________________", true, 8);
                    printLine("\n0. Return back\n", true, 12);
                    int subChoice;
                    cin >> subChoice;
                    if (subChoice == 0) waitAndClear(0, true);
                } else {
                    showNotFoundError("No departments found");
                }
                break;

            case 0: // Back
                return;

            default:
                showInvalidChoice();
                waitAndClear(1, true);
        }
    }
}

/**
 * @brief Handles the Employee sub-menu logic.
 */
void handleEmployeeMenu(HRSystem& hrSystem, Department* departments, int deptCount) {
    int choice = 1;
    while (choice != 0) {
        printLine("\n  Main Menu -> Employee Management\n", true);
        printLine("\t\t1. Add New Employee", true, 6);
        printLine("\t\t2. Edit Employee", true, 6);
        printLine("\t\t3. Delete Employee", true, 6);
        printLine("\t\t4. Assign Employee To Department ", true, 6);
        printLine("\t\t5. Print All Employees", true, 6);
        printLine("\t\t0. Return back\n", true, 12);
        printLine("Enter your choice : ", false, 3);
        cin >> choice;

        int deptId, deptIndex, empId;

        switch (choice) {
            case 1: // Add
                waitAndClear(0, true);
                printLine("\n  Add New Employee\n", true);
                hrSystem.addEmployee();
                showLoadingScreen();
                printLine("\nEmployee Saved Successfully", true, 2);
                waitAndClear(1, true);
                break;

            case 2: // Edit
                waitAndClear(0, true);
                if (hrSystem.getCount() == -1) {
                    showNotFoundError("No employees found to edit");
                    break;
                }
                printLine("\n  Edit Employee\n", true);
                hrSystem.editEmployee();
                break;

            case 3: // Delete
                waitAndClear(0, true);
                if (hrSystem.getCount() == -1) {
                    showNotFoundError("No employees found to delete");
                    break;
                }
                printLine("\n  Delete Employee\n", true);
                hrSystem.delEmployee();
                break;

            case 4: // Assign Department
                waitAndClear(0, true);
                if (deptCount == 0) {
                    showNotFoundError("No departments created yet");
                    break;
                }
                printLine("\n  Assign Employee To Department\n", true);

                printLine("Enter Department ID: ", false, 9);
                cin >> deptId;

                deptIndex = -1;
                for (int i = 0; i < deptCount; i++) {
                    if (departments[i].getID() == deptId) {
                        deptIndex = i;
                        break;
                    }
                }

                if (deptIndex == -1) {
                    printLine("\nDepartment Not Found!", true, 4);
                    waitAndClear(1, true);
                } else {
                    printLine("Enter Employee ID: ", false, 3);
                    cin >> empId;

                    bool success = hrSystem.assignDepartmentToEmployee(empId, &departments[deptIndex]);
                    if (success) {
                        showLoadingScreen(15);
                        printLine("\nSuccessfully Assigned!", true, 2);
                        waitAndClear(1, true);
                    } else {
                        printLine("\nEmployee ID Not Found!", true, 4);
                        waitAndClear(1, true);
                    }
                }
                break;

            case 5: // Print All
                waitAndClear(0, true);
                if (hrSystem.getCount() == -1) {
                    showNotFoundError("No employees found to print");
                    break;
                }
                showLoadingScreen(1);
                waitAndClear(0, true);
                hrSystem.showAll();
                break;

            case 0: // Back
                break;

            default:
                showInvalidChoice();
                waitAndClear(1, true);
        }
    }
}

/**
 * @brief Handles the Search sub-menu logic.
 */
void handleSearchMenu(HRSystem& hrSystem) {
    if (hrSystem.getCount() == -1) {
        showNotFoundError("No employees found to search");
        return;
    }

    int choice = 1;
    while (choice != 0) {
        printLine("\n  Main Menu -> Search\n", true);
        printLine("\t\t1. By ID", true, 6);
        printLine("\t\t2. By Name", true, 6);
        printLine("\t\t3. By Phone", true, 6);
        printLine("\t\t4. By Email", true, 6);
        printLine("\t\t0. Return Back\n", true, 12);
        printLine("Enter your choice : ", false, 3);
        cin >> choice;

        int id;
        string inputStr;

        switch (choice) {
            case 1: // ID
                waitAndClear(0, true);
                printLine("\n  Search by ID\n", true);
                printLine("Enter ID: ", false, 3);
                cin >> id;
                showLoadingScreen(2);
                waitAndClear(1, true);
                hrSystem.searchById(id);
                break;

            case 2: // Name
                waitAndClear(0, true);
                printLine("\n  Search by Name\n", true);
                printLine("Enter Name: ", false, 3);
                cin.ignore();
                getline(cin, inputStr);
                showLoadingScreen(2);
                waitAndClear(1, true);
                hrSystem.searchByName(inputStr);
                break;

            case 3: // Phone
                waitAndClear(0, true);
                printLine("\n  Search by Phone\n", true);
                printLine("Enter Phone: ", false, 3);
                cin.ignore();
                getline(cin, inputStr);
                showLoadingScreen(2);
                waitAndClear(1, true);
                hrSystem.searchByPhone(inputStr);
                break;

            case 4: // Email
                waitAndClear(0, true);
                printLine("\n  Search by Email\n", true);
                printLine("Enter Email: ", false, 3);
                cin.ignore();
                getline(cin, inputStr);
                showLoadingScreen(2);
                waitAndClear(1, true);
                hrSystem.searchByEmail(inputStr);
                break;

            case 0: // Back
                break;

            default:
                showInvalidChoice();
                waitAndClear(1, false);
        }
    }
}

// --- Main Entry Point ---

int main() {
    // Initialize Data Storage
    const unsigned int MAX_DEPARTMENTS = 10;
    Department* departments = new Department[MAX_DEPARTMENTS];
    int departmentCount = 0;

    HRSystem hrSystem(100);

    // Main Menu Loop
    int choice = 1;
    while (choice != 0) {
        waitAndClear(0, true);
        printLine("\n  Main Menu :) \n",1);
        printLine("\t1.Department file",1,6);
        printLine("\t2.Employee Information Management",1,6);
        printLine("\t3.Calculate Total Payroll",1,6);
        printLine("\t4.Search",1,6);
        printLine("\t0.Exit",1,4);
        printLine("\nEnter your choice : ",0,3);
        cin>>choice;

        switch (choice) {
            case 1:
                waitAndClear(0, true);
                handleDepartmentMenu(departments, departmentCount, MAX_DEPARTMENTS);
                break;

            case 2:
                waitAndClear(0, true);
                handleEmployeeMenu(hrSystem, departments, departmentCount);
                break;

            case 3:
                if (hrSystem.getCount() == -1) {
                    waitAndClear(0, true);
                    showNotFoundError("No employees found");
                    break;
                }
                waitAndClear(0, true);
                showLoadingScreen(1);
                waitAndClear(0, true);
                hrSystem.calcTotalPayroll();
                break;

            case 4:
                waitAndClear(0, true);
                handleSearchMenu(hrSystem);
                break;

            case 0:
                printLine("\n\n\n\t\t\t\tGoodbye... :)\n\n\n", true, 112);

                // Clean up memory
                delete[] departments;
                return 0;

            default:
                showInvalidChoice();
                waitAndClear(2, false);
        }
    }

    // Clean up memory if loop breaks
    delete[] departments;
    return 0;
}
