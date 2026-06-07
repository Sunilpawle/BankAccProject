#include <iostream>
#include <limits>
#include <stdexcept>
#include "Bank.h"
using namespace std;


void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int getInt(const string& prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (cin >> val) { clearInput(); return val; }
        cout << "  Invalid input. Try again.\n";
        clearInput();
    }
}

double getDouble(const string& prompt) {
    double val;
    while (true) {
        cout << prompt;
        if (cin >> val) { clearInput(); return val; }
        cout << "  Invalid input. Try again.\n";
        clearInput();
    }
}

string getString(const string& prompt) {
    cout << prompt;
    string s;
    getline(cin, s);
    return s;
}

// ── Menu ──────────────────────────────────────
void printMenu() {
    cout << "\n╔══════════════════════════════════════╗\n";
    cout << "  ║     Bank Account Manager — Menu      ║\n";
    cout << "  ╠══════════════════════════════════════╣\n";
    cout << "  ║  1. Create account                   ║\n";
    cout << "  ║  2. Deposit                          ║\n";
    cout << "  ║  3. Withdraw                         ║\n";
    cout << "  ║  4. View account                     ║\n";
    cout << "  ║  5. Transaction history              ║\n";
    cout << "  ║  6. Apply interest                   ║\n";
    cout << "  ║  7. List all accounts                ║\n";
    cout << "  ║  8. Search by name                   ║\n";
    cout << "  ║  9. Delete account                   ║\n";
    cout << "  ║  0. Exit                             ║\n";
    cout << "  ╚══════════════════════════════════════╝\n";
    cout << "  Choice: ";
}

// ── Main ──────────────────────────────────────
int main() {
    cout << "\n  ====================================\n";
    cout << "   Welcome to Bank Account Manager\n";
    cout << "  ====================================\n";

    Bank bank;
    int choice;

    while (true) {
        printMenu();
        if (!(cin >> choice)) { clearInput(); continue; }
        clearInput();

        try {
            switch (choice) {
            case 1: {
                string name = getString("  Owner name    : ");
                cout << "  Account type  (1=Savings / 2=Current): ";
                int t; cin >> t; clearInput();
                string type = (t == 1) ? "SAVINGS" : "CURRENT";
                double dep = getDouble("  Initial deposit (Rs.): ");
                double extra = (t == 1)
                    ? getDouble("  Interest rate (% p.a.) [default 4.5]: ")
                    : getDouble("  Overdraft limit (Rs.) [default 5000]: ");
                bank.createAccount(name, type, dep, extra);
                break;
            }
            case 2: {
                int accNo = getInt("  Account No: ");
                double amt = getDouble("  Deposit amount (Rs.): ");
                bank.findAccount(accNo)->deposit(amt);
                break;
            }
            case 3: {
                int accNo = getInt("  Account No: ");
                double amt = getDouble("  Withdraw amount (Rs.): ");
                bank.findAccount(accNo)->withdraw(amt);
                break;
            }
            case 4:
                bank.findAccount(getInt("  Account No: "))->display();
                break;
            case 5:
                bank.findAccount(getInt("  Account No: "))->showHistory();
                break;
            case 6:
                bank.findAccount(getInt("  Account No: "))->applyInterest();
                break;
            case 7:
                bank.listAll();
                break;
            case 8: {
                string name = getString("  Search name: ");
                bank.searchByName(name);
                break;
            }
            case 9:
                bank.deleteAccount(getInt("  Account No to delete: "));
                break;
            case 0:
                cout << "\n  Goodbye! Data saved.\n\n";
                return 0;
            default:
                cout << "  Invalid option. Try 0-9.\n";
            }
        }
        catch (const exception& e) {
            cout << "\n  [Error] " << e.what() << "\n";
        }
    }
}