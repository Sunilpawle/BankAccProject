#pragma once
#include <map>
#include <string>
#include "BankAccount.h"
using namespace std;

class Bank {
private:
    map<int, BankAccount*> accounts;
    int nextAccNo;
    const string DATA_FILE = "bank_data.txt";

public:
    Bank();
    ~Bank();

    int         createAccount(const string& name, const string& type, double deposit, double extra = 0);
    BankAccount* findAccount(int accNo);
    void        searchByName(const string& name);
    void        listAll() const;
    void        deleteAccount(int accNo);

    void saveToFile() const;
    void loadFromFile();
};

