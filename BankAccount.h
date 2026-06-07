#pragma once
#include <string>
#include <vector>
#include <fstream>
#include "Transaction.h"
using namespace std;

class BankAccount {
protected:
    int    accountNo;
    string ownerName;
    double balance;
    string accountType;
    vector<Transaction> history;

public:
    BankAccount(int accNo, const string& name, double initialDeposit, const string& type);
    virtual ~BankAccount() {}

    
    int    getAccountNo()   const;
    string getOwnerName()   const;
    double getBalance()     const;
    string getAccountType() const;

   
    void deposit(double amount);
    virtual void withdraw(double amount);
    virtual void display() const;
    void showHistory() const;

    
    virtual void applyInterest() = 0;

   
    virtual void saveToFile(ofstream& out) const;
    void loadHistory(ifstream& in, int count);

    static string currentDate() {
        time_t now = time(nullptr);
        tm t;
        localtime_s(&t, &now);
        char buf[20];
        strftime(buf, sizeof(buf), "%d-%m-%Y %H:%M", &t);
        return string(buf);
    }
};
