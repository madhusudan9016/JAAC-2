
#include <iostream>
#include <string>
using namespace std;

class Account;
class Holder {
private:
    string name;

    friend void authorise(Account&, double, bool, bool);

public:
    Holder(string n) {
        name = n;
    }
};

class Account {
private:
    int accountNo;
    double balance, withdrawn;

    Holder h1, h2;

    static constexpr double SINGLE_LIMIT = 10000;
    static constexpr double DAILY_LIMIT = 50000;

    friend void authorise(Account&, double, bool, bool);

public:
    Account(int no, double b, string n1, string n2)
        : accountNo(no), balance(b), withdrawn(0),
          h1(n1), h2(n2) {}

    void display() {
        cout << "\nAccount No: " << accountNo;
        cout << "\nBalance: Rs. " << balance << endl;
    }
};

void authorise(Account &a, double amount, bool s1, bool s2) {
    try {
        if (amount <= 0)
            throw runtime_error("Invalid withdrawal amount!");

        if (amount > a.balance)
            throw runtime_error("Insufficient balance!");

        if (a.withdrawn + amount > Account::DAILY_LIMIT)
            throw runtime_error("Daily limit exceeded!");

        if (amount <= Account::SINGLE_LIMIT) {
            if (!s1 && !s2)
                throw runtime_error("One signature required!");

            cout << "\nOne signature accepted.";
        }
        else {
            if (!s1 || !s2)
                throw runtime_error("Both signatures required!");

            cout << "\nBoth signatures accepted.";
        }

        a.balance -= amount;
        a.withdrawn += amount;

        cout << "\nWithdrawal Approved!";
        cout << "\nRemaining Balance: Rs. " << a.balance << endl;
    }
    catch (exception &e) {
        cout << "\nWithdrawal Rejected: " << e.what() << endl;
    }
}

int main() {
    Account accounts[2] = {
        Account(101, 100000, "Rahul", "Amit"),
        Account(102, 80000, "Rohit", "Raj")
    };

    int choice;
    double amount;
    char c1, c2;

    cout << "JOINT ACCOUNT AUTHORISATION CHECKER\n";

    for (int i = 0; i < 2; i++) {
        accounts[i].display();
    }

    cout << "\nSelect Account (1 or 2): ";
    cin >> choice;

    if (choice < 1 || choice > 2) {
        cout << "Invalid Account!";
        return 0;
    }

    cout << "Enter Withdrawal Amount: ";
    cin >> amount;

    cout << "Holder 1 signed? (y/n): ";
    cin >> c1;

    cout << "Holder 2 signed? (y/n): ";
    cin >> c2;

    authorise(accounts[choice - 1], amount,
              c1 == 'y' || c1 == 'Y',
              c2 == 'y' || c2 == 'Y');

    return 0;
}
