/*
NAME									ID
1. Bonsa Abilu							ugr/39171/18


===============================================
 BANK ACCOUNT MANAGEMENT SYSTEM
 ===============================================
 Default Login Credentials
 Username : admin
 Password : 1234

 Note for Teacher:
 These credentials are hardcoded only for
 demonstration and testing purposes in this
 academic project.
 =============================================== */
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <ctime>
#include <iomanip>
#include <cstdlib>
using namespace std;

// ---------------- TRANSACTION ----------------
struct Transaction {
    string type;
    double amount;
    string timestamp;

    void save(ofstream &out) const {
        out << type << "|" << amount << "|" << timestamp << "\n";
    }

    bool load(ifstream &in) {
        string line;
        if (!getline(in, line)) return false;
        size_t p1 = line.find('|');
        size_t p2 = line.rfind('|');
        if (p1 == string::npos || p1 == p2) return false;
        type      = line.substr(0, p1);
        amount = atof(line.substr(p1 + 1, p2 - p1 - 1).c_str());
        timestamp = line.substr(p2 + 1);
        return true;
    }
};

string currentTimestamp() {
    time_t now = time(0);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

// ---------------- BANK ACCOUNT ----------------
class BankAccount {
private:
    int accNumber;
    string name;
    string accType;
    double balance;
    string pin;
    vector<Transaction> history;

public:
    BankAccount() : accNumber(0), balance(0) {}

    int    getAccNumber() const { return accNumber; }
    double getBalance()   const { return balance; }
    string getName()      const { return name; }
    string getAccType()   const { return accType; }

    bool verifyPin(const string &p) const { return p == pin; }

    void createAccount() {
        cout << "Enter Account Number: ";
        while (!(cin >> accNumber)) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "Invalid input! Enter number: ";
        }
        cin.ignore(1000, '\n');

        cout << "Enter Name: ";
        getline(cin, name);

        cout << "Enter Account Type (Saving/Current): ";
        getline(cin, accType);

        cout << "Enter Initial Balance: ";
        while (!(cin >> balance) || balance < 0) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "Invalid balance! Enter again: ";
        }
        cin.ignore(1000, '\n');

        cout << "Set a 4-digit PIN for this account: ";
        getline(cin, pin);

        if (balance > 0) {
            Transaction t;
            t.type      = "Initial Deposit";
            t.amount    = balance;
            t.timestamp = currentTimestamp();
            history.push_back(t);
        }

        cout << "Account created successfully.\n";
    }

    void display() const {
        cout << "\nAccount No : " << accNumber
             << "\nName       : " << name
             << "\nType       : " << accType
             << "\nBalance    : " << fixed << setprecision(2) << balance << endl;
    }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            Transaction t;
            t.type      = "Deposit";
            t.amount    = amount;
            t.timestamp = currentTimestamp();
            history.push_back(t);
            cout << "Deposit successful. New balance: " << fixed << setprecision(2) << balance << "\n";
        } else {
            cout << "Invalid amount.\n";
        }
    }

    bool withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            Transaction t;
            t.type      = "Withdrawal";
            t.amount    = amount;
            t.timestamp = currentTimestamp();
            history.push_back(t);
            cout << "Withdrawal successful. New balance: " << fixed << setprecision(2) << balance << "\n";
            return true;
        }
        cout << "Insufficient balance or invalid amount.\n";
        return false;
    }

    void addTransferRecord(const string &type, double amount) {
        Transaction t;
        t.type      = type;
        t.amount    = amount;
        t.timestamp = currentTimestamp();
        history.push_back(t);
    }

    void update() {
        cin.ignore(1000, '\n');
        cout << "Enter new name: ";
        getline(cin, name);
        cout << "Enter new account type: ";
        getline(cin, accType);
        cout << "Account updated successfully.\n";
    }

    // --- Interest Calculator ---
    void calculateInterest() const {
        double rate = (accType == "Saving" || accType == "saving") ? 0.05 : 0.02;
        double interest = balance * rate;
        cout << fixed << setprecision(2);
        cout << "\nAccount Type  : " << accType
             << "\nCurrent Balance: " << balance
             << "\nAnnual Rate   : " << (rate * 100) << "%"
             << "\nInterest (1yr): " << interest
             << "\nBalance + Int : " << (balance + interest) << "\n";
    }

    // --- Mini Statement (last 5) ---
    void miniStatement() const {
        cout << "\n--- Mini Statement (Last 5 Transactions) ---\n";
        cout << left << setw(22) << "Timestamp"
             << setw(20) << "Type"
             << setw(10) << "Amount" << "\n";
        cout << string(52, '-') << "\n";

        int start = max(0, (int)history.size() - 5);
        for (int i = start; i < (int)history.size(); i++) {
            cout << left << setw(22) << history[i].timestamp
                 << setw(20) << history[i].type
                 << fixed << setprecision(2) << history[i].amount << "\n";
        }
        if (history.empty()) cout << "No transactions yet.\n";
    }

    // --- Full Transaction History ---
    void fullHistory() const {
        cout << "\n--- Full Transaction History ---\n";
        cout << left << setw(22) << "Timestamp"
             << setw(20) << "Type"
             << setw(10) << "Amount" << "\n";
        cout << string(52, '-') << "\n";

        for (int i = 0; i < (int)history.size(); i++) {
            cout << left << setw(22) << history[i].timestamp
                 << setw(20) << history[i].type
                 << fixed << setprecision(2) << history[i].amount << "\n";
        }
        if (history.empty()) cout << "No transactions yet.\n";
    }

    // --- Save / Load ---
    void save(ofstream &out) const {
        out << accNumber << "\n"
            << name      << "\n"
            << accType   << "\n"
            << balance   << "\n"
            << pin       << "\n"
            << history.size() << "\n";
        for (int i = 0; i < (int)history.size(); i++)
            history[i].save(out);
    }

    bool load(ifstream &in) {
        if (!(in >> accNumber)) return false;
        in.ignore(1000, '\n');
        getline(in, name);
        getline(in, accType);
        in >> balance;
        in.ignore(1000, '\n');
        getline(in, pin);

        int hCount = 0;
        in >> hCount;
        in.ignore(1000, '\n');
        history.clear();
        for (int i = 0; i < hCount; i++) {
            Transaction t;
            if (t.load(in)) history.push_back(t);
        }
        return true;
    }
};

// ---------------- GLOBAL ----------------
vector<BankAccount> accounts;

// ---------------- FILE ----------------
void loadAccounts() {
    ifstream in("accounts.txt");
    if (!in) return;
    BankAccount acc;
    while (acc.load(in))
        accounts.push_back(acc);
}

void saveAccounts() {
    ofstream out("accounts.txt");
    for (int i = 0; i < (int)accounts.size(); i++)
        accounts[i].save(out);
}

// ---------------- SEARCH ----------------
int findAccount(int accNo) {
    for (int i = 0; i < (int)accounts.size(); i++)
        if (accounts[i].getAccNumber() == accNo) return i;
    return -1;
}

// --- Search by Name ---
void searchByName() {
    cin.ignore(1000, '\n');
    string query;
    cout << "Enter name to search: ";
    getline(cin, query);

    bool found = false;
    for (int i = 0; i < (int)accounts.size(); i++) {
        string accName = accounts[i].getName();
        // case-insensitive contains check
        string lQuery = query, lName = accName;
        for (char &c : lQuery) c = tolower(c);
        for (char &c : lName)  c = tolower(c);
        if (lName.find(lQuery) != string::npos) {
            accounts[i].display();
            found = true;
        }
    }
    if (!found) cout << "No accounts found with that name.\n";
}

// --- All Accounts Report ---
void allAccountsReport() {
    if (accounts.empty()) { cout << "No accounts found.\n"; return; }

    cout << "\n--- All Accounts Report ---\n";
    cout << left << setw(12) << "Acc No"
         << setw(22) << "Name"
         << setw(12) << "Type"
         << setw(12) << "Balance" << "\n";
    cout << string(58, '-') << "\n";

    double total = 0;
    for (int i = 0; i < (int)accounts.size(); i++) {
        cout << left << setw(12) << accounts[i].getAccNumber()
             << setw(22) << accounts[i].getName()
             << setw(12) << accounts[i].getAccType()
             << fixed << setprecision(2) << accounts[i].getBalance() << "\n";
        total += accounts[i].getBalance();
    }
    cout << string(58, '-') << "\n";
    cout << right << setw(46) << "Total: " << fixed << setprecision(2) << total << "\n";
}

// --- PIN helper ---
bool promptPin(int index) {
    cin.ignore(1000, '\n');
    string p;
    cout << "Enter account PIN: ";
    getline(cin, p);
    if (!accounts[index].verifyPin(p)) {
        cout << "Incorrect PIN.\n";
        return false;
    }
    return true;
}

// ---------------- FEATURES ----------------
void createAccount() {
    BankAccount acc;
    acc.createAccount();
    if (findAccount(acc.getAccNumber()) != -1) {
        cout << "Account number already exists!\n";
        return;
    }
    accounts.push_back(acc);
    saveAccounts();
}

void depositMoney() {
    int accNo; double amount;
    cout << "Enter Account Number: "; cin >> accNo;
    int i = findAccount(accNo);
    if (i == -1) { cout << "Account not found.\n"; return; }
    if (!promptPin(i)) return;
    cout << "Enter amount: "; cin >> amount;
    accounts[i].deposit(amount);
    saveAccounts();
}

void withdrawMoney() {
    int accNo; double amount;
    cout << "Enter Account Number: "; cin >> accNo;
    int i = findAccount(accNo);
    if (i == -1) { cout << "Account not found.\n"; return; }
    if (!promptPin(i)) return;
    cout << "Enter amount: "; cin >> amount;
    accounts[i].withdraw(amount);
    saveAccounts();
}

void displayAccount() {
    int accNo;
    cout << "Enter Account Number: "; cin >> accNo;
    int i = findAccount(accNo);
    if (i != -1) accounts[i].display();
    else cout << "Account not found.\n";
}

void updateAccount() {
    int accNo;
    cout << "Enter Account Number: "; cin >> accNo;
    int i = findAccount(accNo);
    if (i == -1) { cout << "Account not found.\n"; return; }
    if (!promptPin(i)) return;
    accounts[i].update();
    saveAccounts();
}

void deleteAccount() {
    int accNo;
    cout << "Enter Account Number: "; cin >> accNo;
    int i = findAccount(accNo);
    if (i == -1) { cout << "Account not found.\n"; return; }
    if (!promptPin(i)) return;
    accounts.erase(accounts.begin() + i);
    saveAccounts();
    cout << "Account deleted.\n";
}

void transferMoney() {
    int from, to; double amount;
    cout << "Sender Account: ";   cin >> from;
    cout << "Receiver Account: "; cin >> to;
    int i = findAccount(from);
    int j = findAccount(to);
    if (i == -1 || j == -1) { cout << "Account not found.\n"; return; }
    if (!promptPin(i)) return;
    cout << "Enter amount: "; cin >> amount;
    if (accounts[i].withdraw(amount)) {
        accounts[j].deposit(amount);
        accounts[i].addTransferRecord("Transfer Out", amount);
        accounts[j].addTransferRecord("Transfer In",  amount);
        saveAccounts();
        cout << "Transfer successful.\n";
    }
}

void checkBalance() {
    int accNo;
    cout << "Enter Account Number: "; cin >> accNo;
    int i = findAccount(accNo);
    if (i == -1) { cout << "Account not found.\n"; return; }
    if (!promptPin(i)) return;
    cout << fixed << setprecision(2)
         << "Current Balance: " << accounts[i].getBalance() << "\n";
}

void transactionHistory() {
    int accNo;
    cout << "Enter Account Number: "; cin >> accNo;
    int i = findAccount(accNo);
    if (i == -1) { cout << "Account not found.\n"; return; }
    if (!promptPin(i)) return;
    accounts[i].fullHistory();
}

void miniStatement() {
    int accNo;
    cout << "Enter Account Number: "; cin >> accNo;
    int i = findAccount(accNo);
    if (i == -1) { cout << "Account not found.\n"; return; }
    if (!promptPin(i)) return;
    accounts[i].miniStatement();
}

void interestCalculator() {
    int accNo;
    cout << "Enter Account Number: "; cin >> accNo;
    int i = findAccount(accNo);
    if (i == -1) { cout << "Account not found.\n"; return; }
    accounts[i].calculateInterest();
}

// ---------------- LOGIN ----------------
bool login() {
    string user, pass;
    cout << "Username: "; cin >> user;
    cout << "Password: "; cin >> pass;
    return (user == "admin" && pass == "1234");
}

// ---------------- MAIN ----------------
int main() {
    loadAccounts();

    if (!login()) {
        cout << "Invalid login.\n";
        return 0;
    }

    int choice;
    do {
        cout << "\n======= BANK SYSTEM =======\n";
        cout << " 1.  Create Account\n";
        cout << " 2.  Deposit\n";
        cout << " 3.  Withdraw\n";
        cout << " 4.  Display Account\n";
        cout << " 5.  Update Account\n";
        cout << " 6.  Delete Account\n";
        cout << " 7.  Transfer\n";
        cout << " 8.  Check Balance\n";
        cout << " 9.  Transaction History\n";
        cout << " 10. Mini Statement\n";
        cout << " 11. Interest Calculator\n";
        cout << " 12. Search by Name\n";
        cout << " 13. All Accounts Report\n";
        cout << " 14. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) {
            cin.clear(); cin.ignore(1000, '\n');
            cout << "Invalid input!\n";
            continue;
        }

        switch (choice) {
            case 1:  createAccount();      break;
            case 2:  depositMoney();       break;
            case 3:  withdrawMoney();      break;
            case 4:  displayAccount();     break;
            case 5:  updateAccount();      break;
            case 6:  deleteAccount();      break;
            case 7:  transferMoney();      break;
            case 8:  checkBalance();       break;
            case 9:  transactionHistory(); break;
            case 10: miniStatement();      break;
            case 11: interestCalculator(); break;
            case 12: searchByName();       break;
            case 13: allAccountsReport();  break;
            case 14: saveAccounts();       break;
            default: cout << "Invalid choice.\n";
        }

    } while (choice != 14);

    cout << "Goodbye!\n";
    return 0;
}
