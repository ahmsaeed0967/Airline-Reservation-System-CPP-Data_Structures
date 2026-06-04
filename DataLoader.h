#ifndef AUTHENTICATESYSTEM_H
#define AUTHENTICATESYSTEM_H

// -------------------------------------------------------------------
// Standard ASCII color codes (Safe for all compilers)
#define RESET   "\033[0m"
#define RED     "\033[31m"      // Errors ke liye 
#define GREEN   "\033[32m"      // Success ke liye 
#define YELLOW  "\033[33m"      // Warnings/Headers ke liye
#define CYAN    "\033[36m"      // Info ke liye 
//------------------------------------------------------------------

#include <iostream>
#include "../utils/StringUtils.h"

using namespace std;

inline bool authenticate()
{
    char username[50];
    char password[50];

    // Header ko Yellow aur Cyan mein rakha ha taake clean lagay
    cout << YELLOW << "\n==========================" << RESET << endl;
    cout << CYAN << "      LOGIN SYSTEM       " << RESET << endl;
    cout << YELLOW << "==========================" << RESET << "\n";

    cout << "Username: ";
    cin.getline(username, 50);

    cout << "Password: ";
    cin.getline(password, 50);

    bool isAccessGranted = false;
    char retryChoice;

    while (!isAccessGranted)
    {
        // Successful login check
        if ((myStrCmp(username, "Ahmed") == 0 && myStrCmp(password, "Ahmed@123") == 0) ||
            (myStrCmp(username, "Hafsa") == 0 && myStrCmp(password, "Hafsa@123") == 0) ||
            (myStrCmp(username, "Naveed") == 0 && myStrCmp(password, "Naveed@123") == 0))
        {
            // Success message in GREEN
            cout << GREEN << "\n[SUCCESS] Login Successful!! Khush Amdeed, " << username << "." << RESET << "\n";
            isAccessGranted = true;
            return true;
        }
        else
        {
            // Error message in RED
            cout << RED << "\n[ERROR] Invalid Credentials. Access Denied." << RESET << endl;

            cout << "Do you want to try again? (y/n): ";
            cin >> retryChoice;
            cin.ignore();

            if (retryChoice == 'n' || retryChoice == 'N')
            {
                cout << YELLOW << "Exiting system... Allah Hafiz!" << RESET << endl;
                return false;
            }

            // Retry input section
            cout << CYAN << "\n--- Please Re-enter Details ---" << RESET << endl;
            cout << "Enter Username: ";
            cin.getline(username, 50);

            cout << "Enter Password: ";
            cin.getline(password, 50);
        }
    }
    return false;
}

#endif