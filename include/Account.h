#ifndef ACCOUNT_H
#define ACCOUNT_H

#include <string>
#include <vector>
#include "Transaction.h"

class Account
{
private:
    int accountNumber;
    std::string name;
    std::string pin;
    double balance;

    std::vector<Transaction> transactions;

public:
    Account(int accountNumber, std::string name, std::string pin, double balance);

    int getAccountNumber() const;
    std::string getName() const;
    std::string getPin() const;
    double getBalance() const;

    void deposit(double amount);
    bool withdraw(double amount);

    bool checkPin(std::string enteredPin) const;

    void addTransaction(Transaction transaction);

    const std::vector<Transaction>& getTransactions() const;

    void displayTransactions() const;
    void displayAccount() const;
};

#endif