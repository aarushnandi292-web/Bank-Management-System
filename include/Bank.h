#ifndef BANK_H
#define BANK_H

#include <vector>
#include <string>
#include "Account.h"

class Bank
{
private:
    std::vector<Account> accounts;

    void accountMenu(Account* account);
    void transferMoney(Account* sender);


public:
    Bank();

    // Console functions
    void createAccount();
    void login();

    // GUI functions
    bool createAccount(
        int accountNumber,
        const std::string& name,
        const std::string& pin,
        double initialBalance
    );

    Account* findAccount(int accountNumber);

    void displayAllAccounts();

    void saveData();
    void loadData();

    void saveTransactions();
    void loadTransactions();
};

#endif