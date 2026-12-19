//Name of this project is VaultCore
// # PolyLedger: Console Banking Engine

// A C++ console program that manages multiple bank accounts using object-oriented design.

// ## Features

// - Choose between multiple accounts (Savings and Current) at startup
// - Check balance, deposit money and withdraw money
// - View the transaction history of the selected account
// - Each transaction records an ID, timestamp, amount and type (deposit or withdrawal)
// - Input validation: rejects letters, out-of-range menu choices, negative amounts, and withdrawals larger than the balance

// ## C++ Concepts Used

// - **Inheritance:** `savingAccount` and `CurrentAccount` inherit from an abstract `account` base class
// - **Abstract class and virtual functions:** `displayinfo()` is pure virtual, and each account type implements its own version
// - **Virtual destructor:** ensures child objects are cleaned up correctly
// - **Smart pointers:** `vector<unique_ptr<account>>` stores accounts with automatic memory management
// - **STL containers:** `vector` for accounts and transaction history
// - **Encapsulation:** data is `protected` and accessed through member functions
// - **Input handling:** `cin.fail()`, `cin.clear()` and `cin.ignore()` for safe user input
// - **Time handling:** `<ctime>` for transaction timestamps

// ## How to Run

// ```bash
// g++ -std=c++17 p07.cpp -o polyledger
// ./polyledger
// ```

// On Windows, run `polyledger.exe` instead.

// ## Known Limitations and Future Improvements

// - Accounts are hardcoded and data is not saved between runs
// - Both account types currently behave the same apart from their label
// - Planned: overdraft limit for Current accounts, minimum balance for Savings, transfers between accounts, account creation from the menu, and file storageultCore Console Banking Suite

#include <iostream>
#include <string>
#include <vector>
#include <memory>
#include <ctime>
#include <limits>
using namespace std;

class transaction
{
    int transactionId;
    string timestamp;
    double amount;
    string Type;

public:
    string getType() const { return Type; }
    transaction(int id, string time, double amt, string Type)
        : transactionId(id), timestamp(time), amount(amt), Type(Type) {}

    int getid() const { return transactionId; }
    string getTimestamp() const { return timestamp; }
    double getAmount() const { return amount; }
};

class account
{
protected:
    double balance;
    string accountNumber;
    string accountHolderName;
    vector<transaction> history;

public:
    virtual ~account() = default;
    account(string accNum, string name, double initialBalance)
        : balance(initialBalance), accountNumber(accNum), accountHolderName(name) {}
    virtual void withdrawal(double amount)
    {
        if (amount <= 0)
        {
            cout << "Please enter a valid amount.\n";
            return;
        }
        if (amount <= balance)
        {
            balance -= amount;

            time_t now = time(0);
            string dt = ctime(&now);
            if (!dt.empty() && dt.back() == '\n')
            {
                dt.pop_back();
            }

            history.push_back(transaction(history.size() + 1, dt, amount, "withdrawal"));
        }
        else
        {
            cout << "Insufficient amount." << endl;
        }
    }
    virtual void deposit(double amount)
    {
        if (amount <= 0)
        {
            cout << "Please enter a valid amount.\n";
            return;
        }
        balance += amount;

        time_t now = time(0);
        string dt = ctime(&now);
        if (!dt.empty() && dt.back() == '\n')
        {
            dt.pop_back();
        }
        history.push_back(transaction(history.size() + 1, dt, amount, "deposit"));
    };

    virtual void displayinfo() const = 0;
    void printTransactionHistory() const
    {
        for (const auto &t : history)
        {
            cout << "ID: " << t.getid()
                 << " | Time: " << t.getTimestamp()
                 << " | Amount: " << t.getAmount()
                 << " | Type: " << t.getType() << endl;
        }
    }
};

class savingAccount : public account
{
public:
    savingAccount(string accNum, string name, double initialBalance)
        : account(accNum, name, initialBalance) {}
    void displayinfo() const override { cout << "[Savings Account] "
                                             << accountNumber << " | Holder: " << accountHolderName << " | Balance: " << balance << "\n"; }
};

class CurrentAccount : public account
{
public:
    CurrentAccount(string accNum, string name, double initialBalance)
        : account(accNum, name, initialBalance) {}
    void displayinfo() const override { cout << "[Current Account] "
                                             << accountNumber << " | Holder: " << accountHolderName << " | Balance: " << balance << "\n"; }
};

class LedgerManager
{
public:
    vector<unique_ptr<account>> accounts;
};

int main()
{
    int choice = 0;
    int activeAccount = 0;
    int selectedAccount = 0;

    LedgerManager manager;
    manager.accounts.push_back(make_unique<savingAccount>("Sa101", "Ayush", 50000.50));
    manager.accounts.push_back(make_unique<CurrentAccount>("Ed123", "raj", 35400.50));
    while (true)
    {

        cout << "== Select Account == " << endl;
        cout << " 1. Ayush (Savings) " << endl;
        cout << " 2. Raj (Current) " << endl;
        cout << "Enter your choice: " << endl;
        cin >> selectedAccount;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << " ==Invalid choice== " << endl;
            continue;
        }
        if (selectedAccount < 1 || selectedAccount > static_cast<int>(manager.accounts.size()))
        {
            cout << "==Invalid account== \n ";
            continue;
        }
        break;
    }
    activeAccount = selectedAccount - 1;

    cout << "\nYou selected:\n";
    manager.accounts[activeAccount]->displayinfo();
    cout << endl;

    manager.accounts[activeAccount]->printTransactionHistory();
    while (choice != 5)
    {
        cout << " 1. Check balance " << endl;
        cout << " 2. Deposit money " << endl;
        cout << " 3. Withdraw money " << endl;
        cout << " 4. View transaction history " << endl;
        cout << " 5 Exit " << endl;
        cin >> choice;
        if (cin.fail())
        {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << " ==Invalid choice== " << endl;
            continue;
        }
        if (choice < 1 || choice > 5)
        {
            cout << "Invalid choice. Please pick 1 through 5\n";
            continue;
        }

        if (choice == 1)
        {
            manager.accounts[activeAccount]->displayinfo();
        }
        else if (choice == 2)
        {
            double depositAmount;
            cout << "Enter the amount to deposit" << endl;
            cin >> depositAmount;
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << " ==Invalid choice== " << endl;
                continue;
            }
            manager.accounts[activeAccount]->deposit(depositAmount);
        }
        else if (choice == 3)
        {
            double withdrawAmount;
            cout << "Enter amount to withdraw " << endl;
            cin >> withdrawAmount;
            if (cin.fail())
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << " ==Invalid choice== " << endl;
                continue;
            }
            manager.accounts[activeAccount]->withdrawal(withdrawAmount);
        }
        else if (choice == 4)
        {
            manager.accounts[activeAccount]->printTransactionHistory();
        }

        else if (choice == 5)
        {
            cout << "== Goodbye ==\n";
            return 0;
        }
    }

    return 0;
}
