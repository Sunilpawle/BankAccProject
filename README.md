# 🏦 Bank Account Manager — C++

A fully functional console-based **Bank Account Manager** built in C++ with a clean multi-file architecture. This project demonstrates core Object-Oriented Programming concepts including Inheritance, Polymorphism, and Abstract Classes.

---

## 📁 Project Structure

```
BankAccProject/
├── Transaction.h / Transaction.cpp      # Transaction struct (date, type, amount)
├── BankAccount.h / BankAccount.cpp      # Abstract base class
├── SavingsAccount.h / SavingsAccount.cpp # Inherits BankAccount
├── CurrentAccount.h / CurrentAccount.cpp # Inherits BankAccount
├── Bank.h / Bank.cpp                    # Manages all accounts (map + file I/O)
└── Main.cpp                             # Menu & input logic
```

---

## ✨ Features

- ✅ Create **Savings** or **Current** account
- ✅ Deposit & Withdraw with validation
- ✅ **Transaction history** with date & time
- ✅ **Monthly interest** calculation (Savings Account)
- ✅ **Overdraft limit** support (Current Account)
- ✅ Search account by name (partial match)
- ✅ List all accounts
- ✅ Delete account
- ✅ **File I/O** — data persists across sessions (`bank_data.txt`)

---

## 🧠 C++ Concepts Used

| Concept | Where Used |
|---|---|
| Abstract Class | `BankAccount` with pure virtual `applyInterest()` |
| Inheritance | `SavingsAccount`, `CurrentAccount` extend `BankAccount` |
| Polymorphism | `withdraw()`, `display()`, `applyInterest()` overridden |
| Virtual Functions | `withdraw()`, `display()`, `saveToFile()` |
| STL — `vector` | Transaction history |
| STL — `map` | Account lookup by account number |
| Exception Handling | Invalid amount, insufficient balance, account not found |
| File I/O (`fstream`) | Save & load all account data |
| Smart Structs | `Transaction` with serialize/deserialize |

---

## 🚀 How to Run

### Prerequisites
- Visual Studio 2022 (with C++ Desktop Development workload)
- OR g++ compiler with C++17 support

### Visual Studio
```
1. Open BankAccProject.vcxproj in Visual Studio
2. Build → Build Solution (Ctrl+Shift+B)
3. Run → Ctrl+F5
```

### g++ (Command Line)
```bash
g++ -std=c++17 -o BankAccProject Transaction.cpp BankAccount.cpp SavingsAccount.cpp CurrentAccount.cpp Bank.cpp Main.cpp
./BankAccProject
```

---

## 📸 Menu Preview

```
  ================================
       Bank Account Manager
  ================================
  1. Create account
  2. Deposit
  3. Withdraw
  4. View account
  5. Transaction history
  6. Apply interest
  7. List all accounts
  8. Search by name
  9. Delete account
  0. Exit
```

---

## 👨‍💻 Author

**Sunil Pawle**  
MCA Graduate | Java & C++ Developer | Pune, India  
[![LinkedIn](https://linkedin.com/in/sunilpawle)
[![GitHub](https://github.com/sunilpawle)

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).
