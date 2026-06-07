#pragma once
#include "BankAccount.h"

class SavingsAccount : public BankAccount {
private:
    double interestRate;   // annual %, e.g. 4.5

public:
    SavingsAccount(int accNo, const string& name, double deposit, double rate = 4.5);

    double getInterestRate() const;

    void applyInterest() override;
    void display()        const override;
    void saveToFile(ofstream& out) const override;
};

