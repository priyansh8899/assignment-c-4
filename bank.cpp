#include <iostream>
#include <cstring>
using namespace std;

class BankAccount {
private:
    int accountNumber;
    char accountHolderName[50];
    double balance;

public:
    BankAccount(int num = 0, const char name[] = "", double bal = 0.0) {
        accountNumber = num;
        strcpy(accountHolderName, name);
        balance = bal;
    }

    virtual ~BankAccount() { }

    int getAccountNumber() { return accountNumber; }
    char* getAccountHolderName() { return accountHolderName; }
    double getBalance() { return balance; }

    virtual void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposited: " << amount << endl;
            cout << "New Balance: " << balance << endl;
        } else {
            cout << "Invalid deposit amount!" << endl;
        }
    }

    virtual void withdraw(double amount) {
        if (amount > 0 && amount <= balance) {
            balance -= amount;
            cout << "Withdrawn: " << amount << endl;
            cout << "New Balance: " << balance << endl;
        } else {
            cout << "Insufficient balance!" << endl;
        }
    }

    virtual void displayAccountInfo() {
        cout << "Account Number: " << accountNumber << endl;
        cout << "Account Holder: " << accountHolderName << endl;
        cout << "Balance: " << balance << endl;
    }

    virtual void calculateInterest() { }
};

class SavingsAccount : public BankAccount {
    double interestRate;
public:
    SavingsAccount(int num, const char name[], double bal, double rate)
        : BankAccount(num, name, bal) {
        interestRate = rate;
    }

    void calculateInterest() {
        double interest = getBalance() * (interestRate / 100);
        cout << "Savings Account Interest: " << interest << endl;
    }

    void displayAccountInfo() {
        BankAccount::displayAccountInfo();
        cout << "Interest Rate: " << interestRate << "%" << endl;
    }
};

class CheckingAccount : public BankAccount {
    double overdraftLimit;
public:
    CheckingAccount(int num, const char name[], double bal, double limit)
        : BankAccount(num, name, bal) {
        overdraftLimit = limit;
    }

    bool checkOverdraft(double amount) {
        return amount <= (getBalance() + overdraftLimit);
    }

    void withdraw(double amount) {
        if (checkOverdraft(amount)) {
            double newBalance = getBalance() - amount;
            cout << "Withdrawn: " << amount << endl;
            cout << "New Balance: " << newBalance << endl;
        } else {
            cout << "Overdraft limit exceeded!" << endl;
        }
    }

    void displayAccountInfo() {
        BankAccount::displayAccountInfo();
        cout << "Overdraft Limit: " << overdraftLimit << endl;
    }
};

class FixedDepositAccount : public BankAccount {
    int term;
    double interestRate;
public:
    FixedDepositAccount(int num, const char name[], double bal, int t, double rate)
        : BankAccount(num, name, bal) {
        term = t;
        interestRate = rate;
    }

    void calculateInterest() {
        double interest = getBalance() * (interestRate / 100) * (term / 12.0);
        cout << "Fixed Deposit Interest for " << term << " months: " << interest << endl;
    }

    void displayAccountInfo() {
        BankAccount::displayAccountInfo();
        cout << "Term: " << term << " months" << endl;
        cout << "Interest Rate: " << interestRate << "%" << endl;
    }
};

BankAccount* acc[10];
int totalAccounts = 0;

void createSavingsAccount() {
    int num; char name[50]; double bal, rate;
    cout << "Enter Account Number: "; cin >> num;
    cout << "Enter Name: "; cin >> name;
    cout << "Enter Balance: "; cin >> bal;
    cout << "Enter Interest Rate: "; cin >> rate;
    acc[totalAccounts++] = new SavingsAccount(num, name, bal, rate);
}

void createCheckingAccount() {
    int num; char name[50]; double bal, limit;
    cout << "Enter Account Number: "; cin >> num;
    cout << "Enter Name: "; cin >> name;
    cout << "Enter Balance: "; cin >> bal;
    cout << "Enter Overdraft Limit: "; cin >> limit;
    acc[totalAccounts++] = new CheckingAccount(num, name, bal, limit);
}

void createFixedDepositAccount() {
    int num; char name[50]; double bal, rate; int term;
    cout << "Enter Account Number: "; cin >> num;
    cout << "Enter Name: "; cin >> name;
    cout << "Enter Balance: "; cin >> bal;
    cout << "Enter Term (months): "; cin >> term;
    cout << "Enter Interest Rate: "; cin >> rate;
    acc[totalAccounts++] = new FixedDepositAccount(num, name, bal, term, rate);
}

void depositMoney() {
    int index; double amount;
    cout << "Enter Account Index: "; cin >> index;
    cout << "Enter Amount: "; cin >> amount;
    if (index < totalAccounts) acc[index]->deposit(amount);
    else cout << "Invalid index!" << endl;
}

void withdrawMoney() {
    int index; double amount;
    cout << "Enter Account Index: "; cin >> index;
    cout << "Enter Amount: "; cin >> amount;
    if (index < totalAccounts) acc[index]->withdraw(amount);
    else cout << "Invalid index!" << endl;
}

void showAccountInfo() {
    int index;
    cout << "Enter Account Index: "; cin >> index;
    if (index < totalAccounts) acc[index]->displayAccountInfo();
    else cout << "Invalid index!" << endl;
}

void calculateInterest() {
    int index;
    cout << "Enter Account Index: "; cin >> index;
    if (index < totalAccounts) acc[index]->calculateInterest();
    else cout << "Invalid index!" << endl;
}

int main() {
    int choice;
    do {
        cout << "\n--- Banking Menu ---\n";
        cout << "1. Create Savings Account\n";
        cout << "2. Create Checking Account\n";
        cout << "3. Create Fixed Deposit Account\n";
        cout << "4. Deposit Money\n";
        cout << "5. Withdraw Money\n";
        cout << "6. Show Account Info\n";
        cout << "7. Calculate Interest\n";
        cout << "8. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: createSavingsAccount(); break;
            case 2: createCheckingAccount(); break;
            case 3: createFixedDepositAccount(); break;
            case 4: depositMoney(); break;
            case 5: withdrawMoney(); break;
            case 6: showAccountInfo(); break;
            case 7: calculateInterest(); break;
            case 8: cout << "Exiting...\n"; break;
            default: cout << "Invalid choice!\n"; break;
        }
    } while (choice != 8);

    return 0;
}
