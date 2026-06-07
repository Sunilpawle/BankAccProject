#pragma once
#include <string>
#include <iostream>
#include <iomanip>
using namespace std;

struct Transaction {
    string date;
    string type;       // "DEPOSIT", "WITHDRAW", "INTEREST"
    double amount;
    double balanceAfter;

    void display() const;
    string serialize() const;
    static Transaction deserialize(const string& line);
};

