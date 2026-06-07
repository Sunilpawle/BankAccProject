#include "Transaction.h"

void Transaction::display() const {
    cout << left
        << setw(18) << date
        << setw(12) << type
        << setw(12) << fixed << setprecision(2) << amount
        << "Rs. " << balanceAfter << "\n";
}

string Transaction::serialize() const {
    return date + "|" + type + "|" + to_string(amount) + "|" + to_string(balanceAfter);
}

Transaction Transaction::deserialize(const string& line) {
    Transaction t;
    size_t p1 = line.find('|');
    size_t p2 = line.find('|', p1 + 1);
    size_t p3 = line.find('|', p2 + 1);
    t.date = line.substr(0, p1);
    t.type = line.substr(p1 + 1, p2 - p1 - 1);
    t.amount = stod(line.substr(p2 + 1, p3 - p2 - 1));
    t.balanceAfter = stod(line.substr(p3 + 1));
    return t;
}
