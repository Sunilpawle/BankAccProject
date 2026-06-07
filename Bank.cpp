#include "Bank.h"
#include "SavingAccount.h"
#include "CurrentAccount.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include <stdexcept>
#include <algorithm>
using namespace std;

Bank::Bank() : nextAccNo(1001) { loadFromFile(); }

Bank::~Bank() {
    saveToFile();
    for (auto& pair : accounts) delete pair.second;
}

int Bank::createAccount(const string& name, const string& type, double deposit, double extra) {
    int accNo = nextAccNo++;
    BankAccount* acc = nullptr;
    if (type == "SAVINGS")
        acc = new SavingsAccount(accNo, name, deposit, (extra > 0 ? extra : 4.5));
    else
        acc = new CurrentAccount(accNo, name, deposit, (extra > 0 ? extra : 5000.0));
    accounts[accNo] = acc;
    cout << "\n  Account created! Account No: " << accNo << "\n";
    return accNo;
}

BankAccount* Bank::findAccount(int accNo) {
    auto it = accounts.find(accNo);
    if (it == accounts.end())
        throw runtime_error("Account #" + to_string(accNo) + " not found.");
    return it->second;
}

void Bank::searchByName(const string& name) {
    bool found = false;
    string lower = name;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    for (auto& pair : accounts) {
        string ownerLower = pair.second->getOwnerName();
        transform(ownerLower.begin(), ownerLower.end(), ownerLower.begin(), ::tolower);
        if (ownerLower.find(lower) != string::npos) {
            pair.second->display();
            found = true;
        }
    }
    if (!found) cout << "  No accounts found for: " << name << "\n";
}

void Bank::listAll() const {
    if (accounts.empty()) { cout << "  No accounts in system.\n"; return; }
    cout << "\n  All Accounts\n";
    cout << "  " << string(60, '-') << "\n";
    cout << left << setw(10) << "  AccNo" << setw(20) << "Owner"
        << setw(12) << "Type" << "Balance\n";
    cout << "  " << string(60, '-') << "\n";
    for (const auto& pair : accounts) {
        BankAccount* a = pair.second;
        cout << "  " << left
            << setw(10) << a->getAccountNo()
            << setw(20) << a->getOwnerName()
            << setw(12) << a->getAccountType()
            << "Rs. " << fixed << setprecision(2) << a->getBalance() << "\n";
    }
}

void Bank::deleteAccount(int accNo) {
    auto it = accounts.find(accNo);
    if (it == accounts.end()) throw runtime_error("Account not found.");
    delete it->second;
    accounts.erase(it);
    cout << "  Account #" << accNo << " deleted.\n";
}

void Bank::saveToFile() const {
    ofstream out(DATA_FILE);
    if (!out) { cerr << "  Could not save data.\n"; return; }
    out << nextAccNo << "\n" << accounts.size() << "\n";
    for (const auto& pair : accounts) pair.second->saveToFile(out);
    cout << "\n  Data saved to " << DATA_FILE << "\n";
}

void Bank::loadFromFile() {
    ifstream in(DATA_FILE);
    if (!in) return;
    int count;
    in >> nextAccNo >> count;
    in.ignore();
    for (int i = 0; i < count; ++i) {
        string type, name;
        int accNo, histCount;
        double balance, extra;
        getline(in, type);
        in >> accNo; in.ignore();
        getline(in, name);
        in >> balance >> histCount; in.ignore();
        BankAccount* acc = nullptr;
        if (type == "SAVINGS") {
            in >> extra; in.ignore();
            acc = new SavingsAccount(accNo, name, 0, extra);
        }
        else {
            in >> extra; in.ignore();
            acc = new CurrentAccount(accNo, name, 0, extra);
        }
        acc->loadHistory(in, histCount);
        accounts[accNo] = acc;
    }
    cout << "  Data loaded from " << DATA_FILE << "\n";
}
