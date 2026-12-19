#ifndef TRANSACTION_H
#define TRANSACTION_H

#include <string>

class Transaction
{
private:
    std::string type;
    double amount;
    std::string details;

public:
    Transaction(
        std::string type,
        double amount,
        std::string details
    );

    std::string getType() const;
    double getAmount() const;
    std::string getDetails() const;

    void displayTransaction() const;
};

#endif