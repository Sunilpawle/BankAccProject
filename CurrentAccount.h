#pragma once
#include "BankAccount.h"

class CurrentAccount : public BankAccount {
private:
    double overdraftLimit;

public:
    CurrentAccount(int accNo, const string& name, double deposit, double overdraft = 5000.0);

    double getOverdraftLimit() const;

    void withdraw(double amount)      override;
    void applyInterest()              override;
    void display()              const override;
    void saveToFile(ofstream& out) const override;
};

