#include "CurrentAccount.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <ctime>
using namespace std;

static string curDate() {
    time_t now = time(nullptr);
    tm t;
    localtime_s(&t, &now);
    char buf[20];
    strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M", &t);
    return string(buf);
}

CurrentAccount::CurrentAccount(int accNo, const string& name, double deposit, double overdraft)
    : BankAccount(accNo, name, deposit, "CURRENT"), overdraftLimit(overdraft) {
}

double CurrentAccount::getOverdraftLimit() const { return overdraftLimit; }

void CurrentAccount::withdraw(double amount) {
    if (amount <= 0)
        throw invalid_argument("Withdrawal amount must be positive.");
    if (amount > balance + overdraftLimit)
        throw runtime_error("Exceeds overdraft limit of Rs. " + to_string((int)overdraftLimit));
    balance -= amount;
    history.push_back({ curDate(), "WITHDRAW", amount, balance });
    cout << "\n  [-] Rs. " << fixed << setprecision(2) << amount
        << " withdrawn. New balance: Rs. " << balance;
    if (balance < 0) cout << "  (Overdraft in use)";
    cout << "\n";
}

void CurrentAccount::applyInterest() {
    cout << "  [!] Current accounts do not earn interest.\n";
}

void CurrentAccount::display() const {
    BankAccount::display();
    cout << "  Overdraft Limit: Rs. " << fixed << setprecision(2) << overdraftLimit << "\n";
}

void CurrentAccount::saveToFile(ofstream& out) const {
    BankAccount::saveToFile(out);
    out << overdraftLimit << "\n";
}
