#include <iostream>
#include <map>
#include <vector>
#include <string>
using namespace std;

struct Account {
    string name;
    double balance;
    vector<pair<string, double>> transactions;
};

map<string, Account> accounts;

void create_account();
void deposit();
void withdraw();
void check_balance();
void transaction_summary();

int main() {
    int choice;
    while (true) {
        cout << "\n=== Bank Management System ===\n";
        cout << "1. Create Account\n2. Deposit\n3. Withdraw\n4. Check Balance\n5. Transaction Summary\n6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch(choice) {
            case 1: create_account(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: check_balance(); break;
            case 5: transaction_summary(); break;
            case 6: return 0;
            default: cout << "Invalid choice!\n";
        }
    }
}

void create_account() {
    string acc_no, name;
    double balance;
    cout << "Enter Account No: "; cin >> acc_no;
    if (accounts.find(acc_no) != accounts.end()) {
        cout << "Account already exists!\n"; 
        return;
    }
    cout << "Enter Name: "; cin.ignore(); getline(cin, name);
    cout << "Enter Initial Balance: "; cin >> balance;

    Account acc;
    acc.name = name;
    acc.balance = balance;
    acc.transactions.push_back({"Initial Balance", balance});
    accounts[acc_no] = acc;
    cout << "Account " << acc_no << " created successfully!\n";
}

void deposit() {
    string acc_no;
    double amount;
    cout << "Enter Account No: "; cin >> acc_no;
    if (accounts.find(acc_no) == accounts.end()) {
        cout << "Account not found!\n"; 
        return;
    }
    cout << "Enter Deposit Amount: "; cin >> amount;
    accounts[acc_no].balance += amount;
    accounts[acc_no].transactions.push_back({"Deposit", amount});
    cout << "Deposited " << amount << " successfully!\n";
}

void withdraw() {
    string acc_no;
    double amount;
    cout << "Enter Account No: "; cin >> acc_no;
    if (accounts.find(acc_no) == accounts.end()) {
        cout << "Account not found!\n"; 
        return;
    }
    cout << "Enter Withdraw Amount: "; cin >> amount;
    if (accounts[acc_no].balance < amount) {
        cout << "Insufficient balance!\n"; 
        return;
    }
    accounts[acc_no].balance -= amount;
    accounts[acc_no].transactions.push_back({"Withdraw", amount});
    cout << "Withdrawn " << amount << " successfully!\n";
}

void check_balance() {
    string acc_no;
    cout << "Enter Account No: "; cin >> acc_no;
    if (accounts.find(acc_no) == accounts.end()) {
        cout << "Account not found!\n"; 
        return;
    }
    cout << "Account Balance: " << accounts[acc_no].balance << endl;
}

void transaction_summary() {
    string acc_no;
    cout << "Enter Account No: "; cin >> acc_no;
    if (accounts.find(acc_no) == accounts.end()) {
        cout << "Account not found!\n"; 
        return;
    }
    cout << "--- Transaction Summary for " << acc_no << " ---\n";
    for (auto &t : accounts[acc_no].transactions) {
        cout << t.first << " : " << t.second << endl;
    }
}
