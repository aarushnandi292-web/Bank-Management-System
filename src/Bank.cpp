#include "../include/Bank.h"
#include <iostream>
#include <string>
#include <fstream>

using namespace std;

Bank::Bank()
{
    loadData();
    loadTransactions();
}


// ============================================================
// CREATE ACCOUNT
// ============================================================

void Bank::createAccount()
{
    int accountNumber;
    string name;
    string pin;
    double initialDeposit;

    cout << "\n========== CREATE ACCOUNT ==========\n";

    cout << "Enter account number: ";
    cin >> accountNumber;

    // Check if account number already exists
    if (findAccount(accountNumber) != nullptr)
    {
        cout << "An account with this number already exists.\n";
        return;
    }

    cout << "Enter your name: ";
    cin.ignore();
    getline(cin, name);

    cout << "Create a PIN: ";
    cin >> pin;

    cout << "Enter initial deposit: ";
    cin >> initialDeposit;

    // Initial deposit cannot be negative
    if (initialDeposit < 0)
    {
        cout << "Initial deposit cannot be negative.\n";
        return;
    }

    // Create account
    Account newAccount(
        accountNumber,
        name,
        pin,
        initialDeposit
    );

    // Record initial deposit as a transaction
    newAccount.addTransaction(
        Transaction(
            "Deposit",
            initialDeposit,
            "Initial account deposit"
        )
    );

    // Add account to bank
    accounts.push_back(newAccount);

    // Save account and transaction data
    saveData();
    saveTransactions();

    cout << "\nAccount created successfully!\n";
    cout << "Account Number: " << accountNumber << endl;
    cout << "Name: " << name << endl;
    cout << "Balance: Rs. " << initialDeposit << endl;

    cout << "====================================\n";
}


// ============================================================
// LOGIN
// ============================================================

void Bank::login()
{
    int accountNumber;
    string pin;

    cout << "\n=============== LOGIN ===============\n";

    cout << "Enter account number: ";
    cin >> accountNumber;

    Account* account = findAccount(accountNumber);

    if (account == nullptr)
    {
        cout << "Account not found.\n";
        return;
    }

    cout << "Enter PIN: ";
    cin >> pin;

    if (!account->checkPin(pin))
    {
        cout << "Incorrect PIN.\n";
        return;
    }

    cout << "\nLogin successful!\n";
    cout << "Welcome, " << account->getName() << "!\n";

    accountMenu(account);
}


// ============================================================
// ACCOUNT MENU
// ============================================================

void Bank::accountMenu(Account* account)
{
    int choice;

    while (true)
    {
        cout << "\n========== ACCOUNT MENU ==========\n";
        cout << "1. Check Balance\n";
        cout << "2. Deposit\n";
        cout << "3. Withdraw\n";
        cout << "4. Transfer Money\n";
        cout << "5. Transaction History\n";
        cout << "6. Account Details\n";
        cout << "7. Logout\n";
        cout << "==================================\n";

        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            // ------------------------------------------------
            // CHECK BALANCE
            // ------------------------------------------------

            case 1:
            {
                cout << "\nCurrent Balance: Rs. "
                     << account->getBalance()
                     << endl;

                break;
            }


            // ------------------------------------------------
            // DEPOSIT
            // ------------------------------------------------

            case 2:
            {
                double amount;

                cout << "\nEnter amount to deposit: ";
                cin >> amount;

                if (amount <= 0)
                {
                    cout << "Invalid amount.\n";
                }
                else
                {
                    account->deposit(amount);

                    Transaction transaction(
                        "Deposit",
                        amount,
                        "Money deposited into account"
                    );

                    account->addTransaction(transaction);

                    saveData();
                    saveTransactions();

                    cout << "Deposit successful!\n";
                    cout << "New Balance: Rs. "
                         << account->getBalance()
                         << endl;
                }

                break;
            }


            // ------------------------------------------------
            // WITHDRAW
            // ------------------------------------------------

            case 3:
            {
                double amount;

                cout << "\nEnter amount to withdraw: ";
                cin >> amount;

                if (account->withdraw(amount))
                {
                    Transaction transaction(
                        "Withdrawal",
                        amount,
                        "Money withdrawn from account"
                    );

                    account->addTransaction(transaction);

                    saveData();
                    saveTransactions();

                    cout << "Withdrawal successful!\n";
                    cout << "New Balance: Rs. "
                         << account->getBalance()
                         << endl;
                }
                else
                {
                    cout << "Withdrawal failed.\n";
                    cout << "Make sure the amount is valid "
                         << "and you have enough balance.\n";
                }

                break;
            }


            // ------------------------------------------------
            // TRANSFER
            // ------------------------------------------------

            case 4:
            {
                transferMoney(account);
                break;
            }


            // ------------------------------------------------
            // TRANSACTION HISTORY
            // ------------------------------------------------

            case 5:
            {
                account->displayTransactions();
                break;
            }


            // ------------------------------------------------
            // ACCOUNT DETAILS
            // ------------------------------------------------

            case 6:
            {
                account->displayAccount();
                break;
            }


            // ------------------------------------------------
            // LOGOUT
            // ------------------------------------------------

            case 7:
            {
                cout << "\nLogging out...\n";
                return;
            }


            default:
            {
                cout << "Invalid choice.\n";
                break;
            }
        }
    }
}


// ============================================================
// TRANSFER MONEY
// ============================================================

void Bank::transferMoney(Account* sender)
{
    int recipientAccountNumber;
    double amount;

    cout << "\n========== TRANSFER MONEY ==========\n";

    cout << "Enter recipient account number: ";
    cin >> recipientAccountNumber;

    // Cannot transfer to yourself
    if (recipientAccountNumber == sender->getAccountNumber())
    {
        cout << "You cannot transfer money to your own account.\n";
        return;
    }

    Account* recipient = findAccount(recipientAccountNumber);

    if (recipient == nullptr) {
        cout << "Account not found!" << endl;
        return;
    }

    cout << "Recipient: "
         << recipient->getName()
         << endl;

    cout << "Enter amount to transfer: ";
    cin >> amount;

    if (amount <= 0)
    {
        cout << "Invalid amount.\n";
        return;
    }

    // Withdraw from sender
    if (!sender->withdraw(amount))
    {
        cout << "Transfer failed.\n";
        cout << "Insufficient balance.\n";
        return;
    }

    // Deposit into recipient
    recipient->deposit(amount);

    // Sender transaction
    Transaction senderTransaction(
        "Transfer",
        amount,
        "Sent to " + recipient->getName()
    );

    sender->addTransaction(senderTransaction);

    // Recipient transaction
    Transaction recipientTransaction(
        "Transfer",
        amount,
        "Received from " + sender->getName()
    );

    recipient->addTransaction(recipientTransaction);

    // Save AFTER both balances have changed
    saveData();
    saveTransactions();

    cout << "\nTransfer successful!\n";
    cout << "Transferred: Rs. " << amount << endl;
    cout << "To: " << recipient->getName() << endl;

    cout << "Remaining Balance: Rs. "
         << sender->getBalance()
         << endl;

    cout << "===================================\n";
}


// ============================================================
// FIND ACCOUNT
// ============================================================

Account* Bank::findAccount(int accountNumber)
{
    for (Account& account : accounts)
    {
        if (account.getAccountNumber() == accountNumber)
        {
            return &account;
        }
    }

    return nullptr;
}


// ============================================================
// DISPLAY ALL ACCOUNTS
// ============================================================

void Bank::displayAllAccounts()
{
    cout << "\n========== ALL ACCOUNTS ==========\n";

    if (accounts.empty())
    {
        cout << "No accounts found.\n";
        return;
    }

    for (const Account& account : accounts)
    {
        account.displayAccount();
    }
}


// ============================================================
// SAVE ACCOUNT DATA
// ============================================================

void Bank::saveData()
{
    ofstream file("../data/accounts.txt");

    if (!file)
    {
        cout << "Error: Could not save account data.\n";
        return;
    }

    for (const Account& account : accounts)
    {
        file << account.getAccountNumber() << "|"
             << account.getName() << "|"
             << account.getPin() << "|"
             << account.getBalance()
             << "\n";
    }

    // IMPORTANT:
    // close AFTER the loop
    file.close();
}


// ============================================================
// LOAD ACCOUNT DATA
// ============================================================

void Bank::loadData()
{
    ifstream file("../data/accounts.txt");

    if (!file)
    {
        return;
    }

    string line;

    while (getline(file, line))
    {
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);

        if (pos1 == string::npos ||
            pos2 == string::npos ||
            pos3 == string::npos)
        {
            continue;
        }

        int accountNumber = stoi(
            line.substr(0, pos1)
        );

        string name = line.substr(
            pos1 + 1,
            pos2 - pos1 - 1
        );

        string pin = line.substr(
            pos2 + 1,
            pos3 - pos2 - 1
        );

        double balance = stod(
            line.substr(pos3 + 1)
        );

        Account account(
            accountNumber,
            name,
            pin,
            balance
        );

        accounts.push_back(account);
    }

    file.close();
}


// ============================================================
// SAVE TRANSACTION DATA
// ============================================================

void Bank::saveTransactions()
{
    ofstream file("../data/transactions.txt");

    if (!file)
    {
        cout << "Error: Could not save transaction data.\n";
        return;
    }

    for (const Account& account : accounts)
    {
        for (const Transaction& transaction :
             account.getTransactions())
        {
            file << account.getAccountNumber() << "|"
                 << transaction.getType() << "|"
                 << transaction.getAmount() << "|"
                 << transaction.getDetails()
                 << "\n";
        }
    }

    file.close();
}


// ============================================================
// LOAD TRANSACTION DATA
// ============================================================

void Bank::loadTransactions()
{
    ifstream file("../data/transactions.txt");

    if (!file)
    {
        return;
    }

    string line;

    while (getline(file, line))
    {
        size_t pos1 = line.find('|');
        size_t pos2 = line.find('|', pos1 + 1);
        size_t pos3 = line.find('|', pos2 + 1);

        if (pos1 == string::npos ||
            pos2 == string::npos ||
            pos3 == string::npos)
        {
            continue;
        }

        int accountNumber = stoi(
            line.substr(0, pos1)
        );

        string type = line.substr(
            pos1 + 1,
            pos2 - pos1 - 1
        );

        double amount = stod(
            line.substr(
                pos2 + 1,
                pos3 - pos2 - 1
            )
        );

        string details = line.substr(
            pos3 + 1
        );

        Account* account = findAccount(accountNumber);

        if (account != nullptr)
        {
            Transaction transaction(
                type,
                amount,
                details
            );

            account->addTransaction(transaction);
        }
    }

    file.close();
}

bool Bank::createAccount(
    int accountNumber,
    const std::string& name,
    const std::string& pin,
    double initialBalance
)
{
    // Check if account already exists
    if (findAccount(accountNumber) != nullptr)
    {
        return false;
    }

    // Validate account number
    if (accountNumber <= 0)
    {
        return false;
    }

    // Validate name
    if (name.empty())
    {
        return false;
    }

    // Validate PIN
    if (pin.empty())
    {
        return false;
    }

    // Validate initial balance
    if (initialBalance < 0)
    {
        return false;
    }

    // Create account
    Account newAccount(
        accountNumber,
        name,
        pin,
        initialBalance
    );

    // Record initial deposit
    newAccount.addTransaction(
        Transaction(
            "Deposit",
            initialBalance,
            "Initial account deposit"
        )
    );

    // Add account to bank
    accounts.push_back(newAccount);

    // Save account and transaction data
    saveData();
    saveTransactions();

    return true;
}
