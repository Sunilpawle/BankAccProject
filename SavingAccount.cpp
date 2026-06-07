#include "SavingAccount.h"
#include <iostream>
#include <iomanip>
#include <ctime>
using namespace std;

static string savDate() {
    time_t now = time(nullptr);
    tm t;
    localtime_s(&t, &now);
    char buf[20];
    strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M", &t);
    return string(buf);
}

SavingsAccount::SavingsAccount(int accNo, const string& name, double deposit, double rate)
    : BankAccount(accNo, name, deposit, "SAVINGS"), interestRate(rate) {
}

double SavingsAccount::getInterestRate() const { return interestRate; }

void SavingsAccount::applyInterest() {
    double interest = balance * (interestRate / 100.0) / 12.0;
    balance += interest;
    history.push_back({ savDate(), "INTEREST", interest, balance });
    cout << "\n  [*] Monthly interest applied: Rs. "
        << fixed << setprecision(2) << interest
        << " | New balance: Rs. " << balance << "\n";
}

void SavingsAccount::display() const {
    BankAccount::display();
    cout << "  Interest Rate: " << interestRate << "% p.a.\n";
}

void SavingsAccount::saveToFile(ofstream& out) const {
    BankAccount::saveToFile(out);
    out << interestRate << "\n";
}