#include "BankAccount.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <ctime>
using namespace std;

// Helper
static string currentDate() {
    time_t now = time(nullptr); 
    tm t;
    localtime_s(&t, &now);
    char buf[20];
    strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M", &t);
    return string(buf);
}

BankAccount::BankAccount(int accNo, const string& name, double initialDeposit, const string& type)
    : accountNo(accNo), ownerName(name), balance(initialDeposit), accountType(type) {
    if (initialDeposit < 0)
        throw invalid_argument("Initial deposit cannot be negative.");
    if (initialDeposit > 0) {
        Transaction t = { currentDate(), "DEPOSIT", initialDeposit, initialDeposit };
        history.push_back(t);
    }
}

int    BankAccount::getAccountNo()   const { return accountNo; }
string BankAccount::getOwnerName()   const { return ownerName; }
double BankAccount::getBalance()     const { return balance; }
string BankAccount::getAccountType() const { return accountType; }

void BankAccount::deposit(double amount) {
    if (amount <= 0)
        throw invalid_argument("Deposit amount must be positive.");
    balance += amount;
    history.push_back({ currentDate(), "DEPOSIT", amount, balance });
    cout << "\n  [+] Rs. " << fixed << setprecision(2) << amount
        << " deposited. New balance: Rs. " << balance << "\n";
}

void BankAccount::withdraw(double amount) {
    if (amount <= 0)
        throw invalid_argument("Withdrawal amount must be positive.");
    if (amount > balance)
        throw runtime_error("Insufficient balance.");
    balance -= amount;
    history.push_back({ currentDate(), "WITHDRAW", amount, balance });
    cout << "\n  [-] Rs. " << fixed << setprecision(2) << amount
        << " withdrawn. New balance: Rs. " << balance << "\n";
}

void BankAccount::display() const {
    cout << "\n  ________________________________________\n";
    cout << "   Account No  : " << accountNo << "\n";
    cout << "    Owner       : " << ownerName << "\n";
    cout << "    Type        : " << accountType << "\n";
    cout << "    Balance     : Rs. " << fixed << setprecision(2) << balance << "\n";
    cout << "  ____________________________________________\n";
}

void BankAccount::showHistory() const {
    if (history.empty()) { cout << "  No transactions found.\n"; return; }
    cout << "\n  Transaction History — Account #" << accountNo << "\n";
    cout << "  " << string(60, '-') << "\n";
    cout << left
        << setw(18) << "  Date"
        << setw(12) << "Type"
        << setw(12) << "Amount"
        << "Balance After\n";
    cout << "  " << string(60, '-') << "\n";
    for (const auto& t : history) { cout << "  "; t.display(); }
}

void BankAccount::saveToFile(ofstream& out) const {
    out << accountType << "\n" << accountNo << "\n"
        << ownerName << "\n" << balance << "\n"
        << history.size() << "\n";
    for (const auto& t : history) out << t.serialize() << "\n";
}

void BankAccount::loadHistory(ifstream& in, int count) {
    history.clear();
    for (int i = 0; i < count; ++i) {
        string line; getline(in, line);
        history.push_back(Transaction::deserialize(line));
    }
    // Restore balance from last transaction
    if (!history.empty())
        balance = history.back().balanceAfter;
}
