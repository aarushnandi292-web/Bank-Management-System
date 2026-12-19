#include "../include/Transaction.h"
#include <iostream>

using namespace std;

Transaction::Transaction(
    string type,
    double amount,
    string details
)
{
    this->type = type;
    this->amount = amount;
    this->details = details;
}

string Transaction::getType() const
{
    return type;
}

double Transaction::getAmount() const
{
    return amount;
}

string Transaction::getDetails() const
{
    return details;
}

void Transaction::displayTransaction() const
{
    cout << "Type    : " << type << endl;
    cout << "Amount  : Rs. " << amount << endl;
    cout << "Details : " << details << endl;
    cout << "------------------------------------\n";
}