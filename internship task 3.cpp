#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class Transaction {
public:
    string type;
    double amount;
    string details;

    Transaction(string t = "", double a = 0, string d = "") {
        type = t;
        amount = a;
        details = d;
    }

    void saveTransaction(string accountNumber) {
        ofstream file(accountNumber + "_transactions.txt", ios::app);
        file << type << " " << amount << " " << details << endl;
        file.close();
    }

    static void showTransactions(string accountNumber) {
        ifstream file(accountNumber + "_transactions.txt");
        string t, d;
        double a;
        cout << "\nRecent Transactions for Account " << accountNumber << ":\n";
        while (file >> t >> a >> d) {
            cout << t << " of " << a << " (" << d << ")\n";
        }
        file.close();
    }
};

class Account {
public:
    string accountNumber;
    double balance;

    Account(string accNo = "", double bal = 0) {
        accountNumber = accNo;
        balance = bal;
    }

    void saveAccount() {
        ofstream file(accountNumber + ".txt");
        file << balance << endl;
        file.close();
    }

    void loadAccount() {
        ifstream file(accountNumber + ".txt");
        if (file) file >> balance;
        file.close();
    }

    void deposit(double amount) {
        balance += amount;
        saveAccount();
        Transaction("Deposit", amount, "Cash").saveTransaction(accountNumber);
        cout << "Deposit successful!\n";
    }

    void withdraw(double amount) {
        if (amount > balance) {
            cout << "Insufficient funds!\n";
            return;
        }
        balance -= amount;
        saveAccount();
        Transaction("Withdraw", amount, "Cash").saveTransaction(accountNumber);
        cout << "Withdrawal successful!\n";
    }

    void transfer(Account &receiver, double amount) {
        if (amount > balance) {
            cout << "Insufficient funds!\n";
            return;
        }
        balance -= amount;
        receiver.balance += amount;
        saveAccount();
        receiver.saveAccount();
        Transaction("TransferOut", amount, receiver.accountNumber).saveTransaction(accountNumber);
        Transaction("TransferIn", amount, accountNumber).saveTransaction(receiver.accountNumber);
        cout << "Transfer successful!\n";
    }

    void showBalance() {
        cout << "Account Balance: " << balance << endl;
    }
};

class Customer {
public:
    string name;
    string accountNumber;

    void createCustomer() {
        cout << "Enter customer name: ";
        cin >> name;
        cout << "Enter new account number: ";
        cin >> accountNumber;

        Account acc(accountNumber, 0);
        acc.saveAccount();

        ofstream file("customers.txt", ios::app);
        file << name << " " << accountNumber << endl;
        file.close();

        cout << "Customer and account created successfully!\n";
    }

    static void listCustomers() {
        ifstream file("customers.txt");
        string n, acc;
        cout << "\nCustomer List:\n";
        while (file >> n >> acc) {
            cout << "Name: " << n << " | Account: " << acc << endl;
        }
        file.close();
    }
};

int main() {
    int choice;
    Customer customer;
    Account account;
    string accNo, recvAccNo;
    double amount;

    while (true) {
        cout << "\n===== Banking System Menu =====";
        cout << "\n1. Create Customer & Account";
        cout << "\n2. Deposit";
        cout << "\n3. Withdraw";
        cout << "\n4. Transfer Funds";
        cout << "\n5. Show Balance";
        cout << "\n6. Show Transactions";
        cout << "\n7. List Customers";
        cout << "\n8. Exit";
        cout << "\nEnter choice: ";
        cin >> choice;

        if (choice == 1) {
            customer.createCustomer();
        }
        else if (choice == 2) {
            cout << "Enter account number: ";
            cin >> accNo;
            account = Account(accNo);
            account.loadAccount();
            cout << "Enter deposit amount: ";
            cin >> amount;
            account.deposit(amount);
        }
        else if (choice == 3) {
            cout << "Enter account number: ";
            cin >> accNo;
            account = Account(accNo);
            account.loadAccount();
            cout << "Enter withdrawal amount: ";
            cin >> amount;
            account.withdraw(amount);
        }
        else if (choice == 4) {
            cout << "Enter your account number: ";
            cin >> accNo;
            cout << "Enter receiver account number: ";
            cin >> recvAccNo;
            account = Account(accNo);
            account.loadAccount();
            Account receiver(recvAccNo);
            receiver.loadAccount();
            cout << "Enter amount to transfer: ";
            cin >> amount;
            account.transfer(receiver, amount);
        }
        else if (choice == 5) {
            cout << "Enter account number: ";
            cin >> accNo;
            account = Account(accNo);
            account.loadAccount();
            account.showBalance();
        }
        else if (choice == 6) {
            cout << "Enter account number: ";
            cin >> accNo;
            Transaction::showTransactions(accNo);
        }
        else if (choice == 7) {
            Customer::listCustomers();
        }
        else if (choice == 8) {
            cout << "Exiting...\n";
            break;
        }
        else {
            cout << "Invalid choice!\n";
        }
    }
    return 0;
}
