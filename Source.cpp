#include <iostream>
#include <string>
using namespace std;

// Abstract base class for all bank accounts
class bankAccount {
protected:
    string name;
    int accountNumber;
    double balance;

public:
    bankAccount(string n = "", int acctNum = 0, double bal = 0.0)
        : name(n), accountNumber(acctNum), balance(bal) {
    }

    virtual ~bankAccount() {}

    string getName() const { return name; }
    int getAccountNumber() const { return accountNumber; }
    double getBalance() const { return balance; }

    virtual void deposit(double amount) {
        balance += amount;
    }

    virtual void withdraw(double amount) = 0; // Pure virtual function
    virtual void createMonthlyStatement() = 0; // Pure virtual function
    virtual void print() const {
        cout << "Name: " << name << ", Account #: " << accountNumber
            << ", Balance: $" << balance;
    }
};

// Abstract class for checking accounts
class checkingAccount : public bankAccount {
public:
    checkingAccount(string n = "", int acctNum = 0, double bal = 0.0)
        : bankAccount(n, acctNum, bal) {
    }

    virtual ~checkingAccount() {}

    virtual void writeCheck(double amount) = 0; // Pure virtual function
};

// Savings account (base class for savings accounts)
class savingsAccount : public bankAccount {
protected:
    double interestRate;

public:
    savingsAccount(string n = "", int acctNum = 0, double bal = 0.0, double rate = 0.0)
        : bankAccount(n, acctNum, bal), interestRate(rate) {
    }

    virtual ~savingsAccount() {}

    void setInterestRate(double rate) { interestRate = rate; }
    double getInterestRate() const { return interestRate; }

    void withdraw(double amount) override {
        if (amount <= balance) {
            balance -= amount;
        }
        else {
            cout << "Insufficient funds." << endl;
        }
    }

    void createMonthlyStatement() override {
        double interest = balance * interestRate / 12;
        balance += interest;
        cout << "Monthly interest added: $" << interest << endl;
    }

    void print() const override {
        bankAccount::print();
        cout << ", Interest Rate: " << interestRate * 100 << "%";
    }
};

// High interest savings account
class highInterestSavings : public savingsAccount {
private:
    double minimumBalance;

public:
    highInterestSavings(string n = "", int acctNum = 0, double bal = 0.0,
        double rate = 0.0, double minBal = 0.0)
        : savingsAccount(n, acctNum, bal, rate), minimumBalance(minBal) {
    }

    void withdraw(double amount) override {
        if (balance - amount >= minimumBalance) {
            balance -= amount;
        }
        else {
            cout << "Withdrawal denied. Would go below minimum balance." << endl;
        }
    }

    void print() const override {
        savingsAccount::print();
        cout << ", Minimum Balance: $" << minimumBalance;
    }
};

// Service charge checking account
class serviceChargeChecking : public checkingAccount {
private:
    int checksRemaining;
    double monthlyFee;

public:
    serviceChargeChecking(string n = "", int acctNum = 0, double bal = 0.0,
        int checks = 0, double fee = 0.0)
        : checkingAccount(n, acctNum, bal), checksRemaining(checks), monthlyFee(fee) {
    }

    void writeCheck(double amount) override {
        if (checksRemaining > 0) {
            if (amount <= balance) {
                balance -= amount;
                checksRemaining--;
            }
            else {
                cout << "Insufficient funds." << endl;
            }
        }
        else {
            cout << "No checks remaining this month." << endl;
        }
    }

    void withdraw(double amount) override {
        if (amount <= balance) {
            balance -= amount;
        }
        else {
            cout << "Insufficient funds." << endl;
        }
    }

    void createMonthlyStatement() override {
        balance -= monthlyFee;
        checksRemaining = 10; // Reset checks for new month
        cout << "Monthly fee deducted: $" << monthlyFee << endl;
    }

    void print() const override {
        bankAccount::print();
        cout << ", Checks Remaining: " << checksRemaining
            << ", Monthly Fee: $" << monthlyFee;
    }
};

// No service charge checking account
class noServiceChargeChecking : public checkingAccount {
protected:
    double interestRate;
    double minimumBalance;

public:
    noServiceChargeChecking(string n = "", int acctNum = 0, double bal = 0.0,
        double rate = 0.0, double minBal = 0.0)
        : checkingAccount(n, acctNum, bal), interestRate(rate), minimumBalance(minBal) {
    }

    void writeCheck(double amount) override {
        if (amount <= balance) {
            balance -= amount;
        }
        else {
            cout << "Insufficient funds." << endl;
        }
    }

    void withdraw(double amount) override {
        if (balance - amount >= minimumBalance) {
            balance -= amount;
        }
        else {
            cout << "Withdrawal denied. Would go below minimum balance." << endl;
        }
    }

    void createMonthlyStatement() override {
        double interest = balance * interestRate / 12;
        balance += interest;
        cout << "Monthly interest added: $" << interest << endl;
    }

    void print() const override {
        bankAccount::print();
        cout << ", Interest Rate: " << interestRate * 100 << "%"
            << ", Minimum Balance: $" << minimumBalance;
    }
};

// High interest checking account
class highInterestChecking : public noServiceChargeChecking {
public:
    highInterestChecking(string n = "", int acctNum = 0, double bal = 0.0,
        double rate = 0.0, double minBal = 0.0)
        : noServiceChargeChecking(n, acctNum, bal, rate, minBal) {
    }

    void print() const override {
        noServiceChargeChecking::print();
        cout << " (High Interest Checking)";
    }
};

// Certificate of deposit account
class certificateOfDeposit : public bankAccount {
private:
    int maturityMonths;
    int currentMonth;
    double interestRate;

public:
    certificateOfDeposit(string n = "", int acctNum = 0, double bal = 0.0,
        int matMonths = 6, double rate = 0.0)
        : bankAccount(n, acctNum, bal), maturityMonths(matMonths),
        currentMonth(0), interestRate(rate) {
    }

    void deposit(double amount) override {
        if (currentMonth == 0) { // Only allow deposits when new
            balance += amount;
        }
        else {
            cout << "Cannot deposit to CD after creation." << endl;
        }
    }

    void withdraw(double amount) override {
        if (currentMonth >= maturityMonths) {
            if (amount <= balance) {
                balance -= amount;
            }
            else {
                cout << "Insufficient funds." << endl;
            }
        }
        else {
            cout << "Early withdrawal penalty applied." << endl;
            balance -= amount * 1.10; // 10% penalty
        }
    }

    void createMonthlyStatement() override {
        double interest = balance * interestRate / 12;
        balance += interest;
        currentMonth++;
        cout << "Monthly interest added: $" << interest << endl;
    }

    void print() const override {
        bankAccount::print();
        cout << ", Maturity Months: " << maturityMonths
            << ", Current Month: " << currentMonth
            << ", Interest Rate: " << interestRate * 100 << "%";
    }
};

int main() {
    // Create some accounts
    savingsAccount regularSavings("John Doe", 1001, 1000.0, 0.02);
    highInterestSavings premiumSavings("Jane Smith", 1002, 5000.0, 0.04, 1000.0);
    serviceChargeChecking basicChecking("Bob Johnson", 2001, 1500.0, 10, 5.0);
    noServiceChargeChecking goodChecking("Alice Williams", 2002, 3000.0, 0.01, 500.0);
    highInterestChecking bestChecking("Charlie Brown", 2003, 10000.0, 0.015, 2000.0);
    certificateOfDeposit myCD("Diana Prince", 3001, 8000.0, 12, 0.05);

    // Array of bank accounts 
    bankAccount* accounts[] = {
        &regularSavings,
        &premiumSavings,
        &basicChecking,
        &goodChecking,
        &bestChecking,
        &myCD
    };

    // account operations
    cout << "Initial Account Information:" << endl;
    for (int i = 0; i < 6; i++) {
        accounts[i]->print();
        cout << endl;
    }

    cout << "\nMaking some transactions..." << endl;
    regularSavings.deposit(500.0);
    premiumSavings.withdraw(1000.0);
    basicChecking.writeCheck(200.0);
    goodChecking.withdraw(400.0);
    bestChecking.deposit(1000.0);
    myCD.withdraw(1000.0); // Early withdrawal penalty

    cout << "\nCreating monthly statements..." << endl;
    for (int i = 0; i < 6; i++) {
        accounts[i]->createMonthlyStatement();
    }

    cout << "\nFinal Account Information:" << endl;
    for (int i = 0; i < 6; i++) {
        accounts[i]->print();
        cout << endl;
    }

    return 0;
}