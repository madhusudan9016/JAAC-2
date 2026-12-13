# Joint Account Authorisation Checker (JAAC)

A C++ console program that checks whether a withdrawal from a joint bank account is allowed, based on the amount, the account balance, the daily withdrawal limit, and which of the two account holders have signed.

## What it does

Each account has two joint holders. A withdrawal is approved only if it passes every check below, in this order:

| Check | Rule |
| --- | --- |
| Valid amount | The amount must be greater than 0. |
| Sufficient balance | The amount cannot be more than the current balance. |
| Daily limit | The total withdrawn from that account in the day cannot go above Rs. 50,000. |
| Signatures (up to Rs. 10,000) | At least one holder must sign. |
| Signatures (above Rs. 10,000) | Both holders must sign. |

If every check passes, the amount is deducted from the balance, added to the day's withdrawn total, and the program prints the remaining balance. If any check fails, the withdrawal is rejected and the reason is printed. The balance is not changed on a rejection.

When the program starts it displays both accounts, then asks you to pick an account (1 or 2), enter the withdrawal amount, and answer whether holder 1 and holder 2 have signed.

The daily total is kept in memory for each account, so it resets when the program is restarted.

## OOP concepts demonstrated

- **Classes and objects** - `Account` and `Holder` are user-defined classes; two `Account` objects are created in `main()`.
- **Encapsulation** - `accountNo`, `balance` and `withdrawn` are private in `Account`, and `name` is private in `Holder`. Outside code can only reach them through the class interface.
- **Friend function** - `authorise()` is declared as a friend inside both `Account` and `Holder`, so it can read and update private members of both classes without making them public. A forward declaration (`class Account;`) lets `Holder` name it.
- **Constructor initialiser list** - `Account(int, double, string, string)` sets `accountNo`, `balance`, `withdrawn`, and both `Holder` objects in its initialiser list.
- **Static `constexpr` class constants** - `SINGLE_LIMIT` (10,000) and `DAILY_LIMIT` (50,000) belong to the class rather than to any one object, and are used as `Account::SINGLE_LIMIT`.
- **Arrays of objects** - `Account accounts[2]` holds both accounts, and the selected account is passed as `accounts[choice - 1]`.
- **Exception handling** - `authorise()` throws `std::runtime_error` for each failed check and catches it with `catch (exception &e)`, printing `e.what()` as the rejection reason.
- **Objects as members** - each `Account` contains two `Holder` objects, built through the constructor initialiser list.

## File structure

```
jaac.cpp      # the whole program: Holder, Account, authorise(), main()
README.md     # this file
```

The project is a single translation unit. There is no separate header or build system.

## How to compile and run

```bash
g++ jaac.cpp -o jaac
./jaac
```

The code uses `static constexpr` members and an initialiser list, so compile with C++11 or later. Any recent `g++` or `clang++` does this by default; if yours does not, add the flag:

```bash
g++ -std=c++11 jaac.cpp -o jaac
```

## Sample run

**Approved - one signature, amount within the single-signature limit:**

```
JOINT ACCOUNT AUTHORISATION CHECKER

Account No: 101
Balance: Rs. 100000

Account No: 102
Balance: Rs. 80000

Select Account (1 or 2): 1
Enter Withdrawal Amount: 8000
Holder 1 signed? (y/n): y
Holder 2 signed? (y/n): n

One signature accepted.
Withdrawal Approved!
Remaining Balance: Rs. 92000
```

**Rejected - amount above Rs. 10,000 with only one signature:**

```
Select Account (1 or 2): 1
Enter Withdrawal Amount: 20000
Holder 1 signed? (y/n): y
Holder 2 signed? (y/n): n

Withdrawal Rejected: Both signatures required!
```

**Rejected - not enough balance:**

```
Select Account (1 or 2): 2
Enter Withdrawal Amount: 200000
Holder 1 signed? (y/n): y
Holder 2 signed? (y/n): y

Withdrawal Rejected: Insufficient balance!
```

The other rejection messages are `Invalid withdrawal amount!` (amount of 0 or less), `Daily limit exceeded!` (the day's total would cross Rs. 50,000) and `One signature required!` (amount up to Rs. 10,000 with neither holder signed). An account number other than 1 or 2 prints `Invalid Account!` and exits.

## Requirements

- A C++11 or later compiler (`g++`, `clang++`, or MSVC)
- No external libraries - only the standard headers `<iostream>` and `<string>`

## Author

Madhusudan Suthar
B.Tech CSE (AI), Arya College of Engineering
