/*
    PROJECT TITLE : SmartBank - Smart Banking Management System
    SUBJECT      : Object Oriented Programming with C++
    LEVEL        : RGPV 3rd Semester CSIT Mini Project
    LANGUAGE     : C++17

    CONCEPTS DEMONSTRATED:
    Unit I   : Functions, loops, strings, function overloading, default arguments,
               inline function, references, arrays/containers.
    Unit II  : Classes, objects, constructors, destructor, static data,
               object as function argument.
    Unit III : Inheritance, protected/private/public access, virtual functions,
               runtime polymorphism, operator overloading.
    Unit IV  : Pointers, this pointer, new/delete, friend function, friend class.
    Unit V   : File handling, streams, templates, STL vector, exception handling.

    NOTE:
    This is an educational banking simulation. It does not connect to real banks,
    payment networks, or real customer accounts.
*/

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>
#include <stdexcept>
#include <algorithm>

using namespace std;

const string ACCOUNT_FILE = "smartbank_accounts.txt";
const string TRANSACTION_FILE = "smartbank_transactions.txt";

inline bool isValidAmount(double amount) {
    return amount > 0;
}

// ------------------------- BASE CLASS -------------------------
class Account {
protected:
    int accountNumber;
    string holderName;
    double balance;

    static int totalAccounts;

public:
    Account() {
        accountNumber = 0;
        holderName = "Unknown";
        balance = 0;
        totalAccounts++;
    }

    Account(int number, string name, double amount = 0) {
        if (amount < 0)
            throw invalid_argument("Opening balance cannot be negative.");

        accountNumber = number;
        holderName = name;
        balance = amount;
        totalAccounts++;
    }

    virtual ~Account() {
        totalAccounts--;
    }

    int getAccountNumber() const {
        return accountNumber;
    }

    string getHolderName() const {
        return holderName;
    }

    double getBalance() const {
        return balance;
    }

    // Demonstrates this pointer.
    void updateHolderName(string holderName) {
        this->holderName = holderName;
    }

    void deposit(double amount) {
        if (!isValidAmount(amount))
            throw invalid_argument("Amount must be greater than zero.");

        balance += amount;
    }

    virtual void withdraw(double amount) {
        if (!isValidAmount(amount))
            throw invalid_argument("Amount must be greater than zero.");

        if (amount > balance)
            throw runtime_error("Insufficient balance.");

        balance -= amount;
    }

    virtual void calculateInterest() const = 0;

    virtual string getAccountType() const = 0;

    virtual void displayDetails() const {
        cout << "\nAccount Number : " << accountNumber
             << "\nHolder Name    : " << holderName
             << "\nAccount Type   : " << getAccountType()
             << "\nBalance        : Rs. " << fixed << setprecision(2)
             << balance << '\n';
    }

    static int getTotalAccounts() {
        return totalAccounts;
    }

    // Operator overloading: compare two account balances.
    bool operator>(const Account& other) const {
        return balance > other.balance;
    }

    // Friend function can access private/protected account information.
    friend void compareAccounts(const Account& first, const Account& second);

    // Friend class declaration.
    friend class BankReport;
};

int Account::totalAccounts = 0;

// ------------------------- DERIVED CLASS -------------------------
class SavingsAccount : public Account {
public:
    SavingsAccount() : Account() {}

    SavingsAccount(int number, string name, double amount)
        : Account(number, name, amount) {}

    string getAccountType() const override {
        return "Savings";
    }

    void calculateInterest() const override {
        double interest = balance * 0.04;
        cout << "Estimated yearly interest (4%): Rs. "
             << fixed << setprecision(2) << interest << '\n';
    }
};

// ------------------------- DERIVED CLASS -------------------------
class CurrentAccount : public Account {
public:
    CurrentAccount() : Account() {}

    CurrentAccount(int number, string name, double amount)
        : Account(number, name, amount) {}

    string getAccountType() const override {
        return "Current";
    }

    void withdraw(double amount) override {
        if (!isValidAmount(amount))
            throw invalid_argument("Amount must be greater than zero.");

        // Educational example: current account allows withdrawal
        // only up to the available balance.
        if (amount > balance)
            throw runtime_error("Insufficient balance.");

        balance -= amount;
    }

    void calculateInterest() const override {
        cout << "Current account: no interest is calculated in this demo.\n";
    }
};

// ------------------------- FRIEND FUNCTION -------------------------
void compareAccounts(const Account& first, const Account& second) {
    cout << "\nBalance comparison:\n";

    if (first.balance > second.balance)
        cout << first.holderName << " has the higher balance.\n";
    else if (first.balance < second.balance)
        cout << second.holderName << " has the higher balance.\n";
    else
        cout << "Both accounts have equal balances.\n";
}

// ------------------------- FRIEND CLASS -------------------------
class BankReport {
public:
    static void showPrivateSummary(const Account& account) {
        cout << "\n--- Account Summary (Friend Class) ---\n";
        cout << "Account Number : " << account.accountNumber << '\n';
        cout << "Customer       : " << account.holderName << '\n';
        cout << "Balance        : Rs. " << fixed << setprecision(2)
             << account.balance << '\n';
    }
};

// ------------------------- TEMPLATE FUNCTION -------------------------
template <class T>
void showCount(const vector<T>& records, const string& label) {
    cout << label << records.size() << '\n';
}

// ------------------------- TRANSACTION CLASS -------------------------
class Transaction {
    int accountNumber;
    string type;
    double amount;

public:
    Transaction(int number, string transactionType, double value)
        : accountNumber(number), type(transactionType), amount(value) {}

    void saveToFile() const {
        ofstream fout(TRANSACTION_FILE, ios::app);

        if (!fout)
            throw runtime_error("Unable to open transaction file.");

        fout << accountNumber << " | " << type << " | "
             << fixed << setprecision(2) << amount << '\n';
    }
};

// ------------------------- BANK CLASS -------------------------
class Bank {
    vector<Account*> accounts;

public:
    Bank() {
        loadAccounts();
    }

    ~Bank() {
        saveAccounts();

        for (Account* account : accounts)
            delete account;
    }

    // Function overloading: search by account number.
    Account* searchAccount(int number) {
        for (Account* account : accounts) {
            if (account->getAccountNumber() == number)
                return account;
        }
        return nullptr;
    }

    // Function overloading: search by customer name.
    void searchAccount(const string& name) const {
        bool found = false;

        for (const Account* account : accounts) {
            if (account->getHolderName() == name) {
                account->displayDetails();
                found = true;
            }
        }

        if (!found)
            cout << "No account found for this name.\n";
    }

    void createAccount() {
        int number, type;
        string name;
        double amount;

        cout << "\nEnter account number: ";
        cin >> number;

        if (searchAccount(number) != nullptr) {
            cout << "This account number already exists.\n";
            return;
        }

        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        cout << "Enter customer name: ";
        getline(cin, name);

        if (name.empty()) {
            cout << "Name cannot be empty.\n";
            return;
        }

        cout << "Select account type (1. Savings  2. Current): ";
        cin >> type;

        if (type != 1 && type != 2) {
            cout << "Invalid account type.\n";
            return;
        }

        cout << "Enter opening balance: Rs. ";
        cin >> amount;

        if (amount < 0) {
            cout << "Opening balance cannot be negative.\n";
            return;
        }

        Account* newAccount = nullptr;

        if (type == 1)
            newAccount = new SavingsAccount(number, name, amount);
        else
            newAccount = new CurrentAccount(number, name, amount);

        accounts.push_back(newAccount);
        saveAccounts();

        cout << "Account created successfully.\n";
    }

    void depositMoney() {
        int number;
        double amount;

        cout << "Enter account number: ";
        cin >> number;

        Account* account = searchAccount(number);

        if (account == nullptr) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Enter deposit amount: Rs. ";
        cin >> amount;

        try {
            account->deposit(amount);
            Transaction(number, "Deposit", amount).saveToFile();
            saveAccounts();
            cout << "Deposit successful. New balance: Rs. "
                 << fixed << setprecision(2) << account->getBalance() << '\n';
        }
        catch (const exception& error) {
            cout << "Error: " << error.what() << '\n';
        }
    }

    void withdrawMoney() {
        int number;
        double amount;

        cout << "Enter account number: ";
        cin >> number;

        Account* account = searchAccount(number);

        if (account == nullptr) {
            cout << "Account not found.\n";
            return;
        }

        cout << "Enter withdrawal amount: Rs. ";
        cin >> amount;

        try {
            account->withdraw(amount);
            Transaction(number, "Withdrawal", amount).saveToFile();
            saveAccounts();
            cout << "Withdrawal successful. New balance: Rs. "
                 << fixed << setprecision(2) << account->getBalance() << '\n';
        }
        catch (const exception& error) {
            cout << "Error: " << error.what() << '\n';
        }
    }

    void transferMoney() {
        int fromNumber, toNumber;
        double amount;

        cout << "Enter sender account number: ";
        cin >> fromNumber;

        cout << "Enter receiver account number: ";
        cin >> toNumber;

        Account* sender = searchAccount(fromNumber);
        Account* receiver = searchAccount(toNumber);

        if (sender == nullptr || receiver == nullptr) {
            cout << "Sender or receiver account not found.\n";
            return;
        }

        if (fromNumber == toNumber) {
            cout << "Sender and receiver must be different accounts.\n";
            return;
        }

        cout << "Enter transfer amount: Rs. ";
        cin >> amount;

        try {
            if (!isValidAmount(amount))
                throw invalid_argument("Amount must be greater than zero.");

            sender->withdraw(amount);
            receiver->deposit(amount);

            Transaction(fromNumber, "Transfer Sent", amount).saveToFile();
            Transaction(toNumber, "Transfer Received", amount).saveToFile();

            saveAccounts();
            cout << "Transfer completed successfully.\n";
        }
        catch (const exception& error) {
            cout << "Error: " << error.what() << '\n';
        }
    }

    void checkBalance() {
        int number;

        cout << "Enter account number: ";
        cin >> number;

        Account* account = searchAccount(number);

        if (account == nullptr) {
            cout << "Account not found.\n";
            return;
        }

        account->displayDetails();
        account->calculateInterest();

        BankReport::showPrivateSummary(*account);
    }

    void displayAllAccounts() const {
        if (accounts.empty()) {
            cout << "No accounts available.\n";
            return;
        }

        cout << "\n========== ALL BANK ACCOUNTS ==========\n";

        for (const Account* account : accounts)
            account->displayDetails();

        showCount(accounts, "Total accounts in this bank: ");
        cout << "Current account objects: "
             << Account::getTotalAccounts() << '\n';
    }

    void compareTwoAccounts() {
        int firstNumber, secondNumber;

        cout << "Enter first account number: ";
        cin >> firstNumber;

        cout << "Enter second account number: ";
        cin >> secondNumber;

        Account* first = searchAccount(firstNumber);
        Account* second = searchAccount(secondNumber);

        if (first == nullptr || second == nullptr) {
            cout << "One or both accounts were not found.\n";
            return;
        }

        compareAccounts(*first, *second);

        if (*first > *second)
            cout << "Operator overloading: First account has more balance.\n";
        else if (*second > *first)
            cout << "Operator overloading: Second account has more balance.\n";
        else
            cout << "Operator overloading: Both balances are equal.\n";
    }

    void showTransactionHistory() const {
        ifstream fin(TRANSACTION_FILE);

        if (!fin) {
            cout << "No transaction history available yet.\n";
            return;
        }

        string line;
        cout << "\n========== TRANSACTION HISTORY ==========\n";

        while (getline(fin, line))
            cout << line << '\n';
    }

    void saveAccounts() const {
        ofstream fout(ACCOUNT_FILE);

        if (!fout)
            throw runtime_error("Unable to save account records.");

        for (const Account* account : accounts) {
            fout << account->getAccountType() << '|'
                 << account->getAccountNumber() << '|'
                 << account->getHolderName() << '|'
                 << fixed << setprecision(2)
                 << account->getBalance() << '\n';
        }
    }

    void loadAccounts() {
        ifstream fin(ACCOUNT_FILE);

        if (!fin)
            return; // First run: file will be created when data is saved.

        string line;

        while (getline(fin, line)) {
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            size_t p3 = line.find('|', p2 + 1);

            if (p1 == string::npos || p2 == string::npos ||
                p3 == string::npos)
                continue;

            string type = line.substr(0, p1);
            int number = 0;
            double amount = 0;

            try {
                number = stoi(line.substr(p1 + 1, p2 - p1 - 1));
                string name = line.substr(p2 + 1, p3 - p2 - 1);
                amount = stod(line.substr(p3 + 1));

                if (searchAccount(number) != nullptr || amount < 0)
                    continue;

                Account* account = nullptr;

                if (type == "Savings")
                    account = new SavingsAccount(number, name, amount);
                else if (type == "Current")
                    account = new CurrentAccount(number, name, amount);

                if (account != nullptr)
                    accounts.push_back(account);
            }
            catch (...) {
                // Skip a damaged or invalid record.
            }
        }
    }
};

// ------------------------- MAIN FUNCTION -------------------------
int main() {
    Bank bank;
    int choice;

    do {
        cout << "\n";
        cout << "============================================\n";
        cout << "          SMARTBANK MANAGEMENT SYSTEM       \n";
        cout << "============================================\n";
        cout << "1.  Create New Account\n";
        cout << "2.  Deposit Money\n";
        cout << "3.  Withdraw Money\n";
        cout << "4.  Transfer Money\n";
        cout << "5.  Check Account Balance\n";
        cout << "6.  Display All Accounts\n";
        cout << "7.  Search Account by Name\n";
        cout << "8.  Compare Two Accounts\n";
        cout << "9.  View Transaction History\n";
        cout << "0.  Exit\n";
        cout << "--------------------------------------------\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cout << "Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        try {
            switch (choice) {
                case 1:
                    bank.createAccount();
                    break;

                case 2:
                    bank.depositMoney();
                    break;

                case 3:
                    bank.withdrawMoney();
                    break;

                case 4:
                    bank.transferMoney();
                    break;

                case 5:
                    bank.checkBalance();
                    break;

                case 6:
                    bank.displayAllAccounts();
                    break;

                case 7: {
                    string name;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Enter customer name: ";
                    getline(cin, name);
                    bank.searchAccount(name);
                    break;
                }

                case 8:
                    bank.compareTwoAccounts();
                    break;

                case 9:
                    bank.showTransactionHistory();
                    break;

                case 0:
                    cout << "Thank you for using SmartBank!\n";
                    break;

                default:
                    cout << "Invalid choice. Please try again.\n";
            }
        }
        catch (const exception& error) {
            cout << "System error: " << error.what() << '\n';
        }

    } while (choice != 0);

    return 0;
}