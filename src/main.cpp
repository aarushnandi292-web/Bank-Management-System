#include "../include/Bank.h"
#include <iostream>

using namespace std;

int main()
{
    Bank bank;

    int choice;

    while (true)
    {
        cout << "\n";
        cout << "========================================\n";
        cout << "       BANK MANAGEMENT SYSTEM\n";
        cout << "========================================\n";
        cout << "1. Create Account\n";
        cout << "2. Login\n";
        cout << "3. Display All Accounts\n";
        cout << "4. Exit\n";
        cout << "========================================\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                bank.createAccount();
                break;

            case 2:
                bank.login();
                break;

            case 3:
                bank.displayAllAccounts();
                break;

            case 4:
                cout << "\nThank you for using the Bank Management System!\n";
                return 0;

            default:
                cout << "Invalid choice.\n";
        }
    }
}