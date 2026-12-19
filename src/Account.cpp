#include "../include/Account.h"
#include <iostream>

using namespace std;

Account::Account(
    int accountNumber,
    string name,
    string pin,
    double balance
)
{
    this->accountNumber = accountNumber;
    this->name = name;
    this->pin = pin;
    this->balance = balance;
}

int Account::getAccountNumber() const
{
    return accountNumber;
}

string Account::getName() const
{
    return name;
}

string Account::getPin() const
{
    return pin;
}

double Account::getBalance() const
{
    return balance;
}

void Account::deposit(double amount)
{
    if (amount > 0)
    {
        balance += amount;
    }
}

bool Account::withdraw(double amount)
{
    if (amount <= 0)
    {
        return false;
    }

    if (amount > balance)
    {
        return false;
    }

    balance -= amount;

    return true;
}

bool Account::checkPin(string enteredPin) const
{
    return enteredPin == pin;
}

void Account::addTransaction(Transaction transaction)
{
    transactions.push_back(transaction);
}

const vector<Transaction>& Account::getTransactions() const
{
    return transactions;
}

void Account::displayTransactions() const
{
    cout << "\n========== TRANSACTION HISTORY ==========\n";

    if (transactions.empty())
    {
        cout << "No transactions found.\n";
        return;
    }

    for (const Transaction& transaction : transactions)
    {
        transaction.displayTransaction();
    }
}

void Account::displayAccount() const
{
    cout << "\n========== ACCOUNT DETAILS ==========\n";
    cout << "Account Number : " << accountNumber << endl;
    cout << "Name           : " << name << endl;
    cout << "Balance        : Rs. " << balance << endl;
    cout << "=====================================\n";
}