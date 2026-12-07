# Inter-Account Fund Transfer & Statement Ledger

## Project Overview

The **Inter-Account Fund Transfer & Statement Ledger** is a console-based banking application developed using C++. It allows users to transfer money between Savings Accounts and Current Accounts while maintaining transaction records in a ledger file.

The project demonstrates Object-Oriented Programming concepts, Friend Functions, File Handling, Constructors, and basic transaction validation.

## Technologies Used

- Programming Language: C++
- IDE: Dev-C++ 5.11
- File Handling: C++ File Streams
- Database/File: `ledger.txt`

## Features

1. **Savings Account:** Maintains savings account details and balance.
2. **Current Account:** Maintains current account details and balance.
3. **Fund Transfer:** Supports transfers in both directions.
4. **Daily Transfer Limit:** Checks the maximum daily transfer amount.
5. **Minimum Balance:** Maintains a minimum account balance of ₹1,000.
6. **Transaction Ledger:** Stores successful and failed transactions.
7. **Account Statement:** Displays transaction history for a specific account.
8. **Input Validation:** Handles invalid menu choices and transaction amounts.

## Account Details

| Account Type | Account Number | Initial Balance |
|---|---|---:|
| Savings Account | 1001 | ₹30,000 |
| Current Account | 2001 | ₹50,000 |

### Transfer Limits

| Account Type | Daily Limit |
|---|---:|
| Savings Account | ₹20,000 |
| Current Account | ₹50,000 |

## Project Structure

```text
Banking-Project/
│
├── Banking.cpp
├── ledger.txt
└── README.md
```

**Note:** `ledger.txt` is automatically created when the first transaction is recorded.

## Menu Options

```text
========== BANKING SYSTEM ==========

1. Account Details
2. Savings To Current Transfer
3. Current To Savings Transfer
4. View Account Statement
5. Exit
```

## How to Run the Project

### Step 1: Download or Clone

Download the project files to your computer.

### Step 2: Open the Source Code

Open `Banking.cpp` in Dev-C++ or any C++ compiler.

### Step 3: Compile the Program

```bash
g++ Banking.cpp -o Banking
```

### Step 4: Run the Program

On Windows:

```bash
Banking.exe
```

## OOP Concepts Used

| Concept | Implementation |
|---|---|
| Classes & Objects | SavingsAcc and CurrentAcc |
| Constructors | Initialize account details |
| Friend Functions | Access private account balances |
| Encapsulation | Keep account data private |
| File Handling | Store and read transaction records |
| Static Functions | Ledger management |
| Array of Objects | Can be used to manage multiple accounts |

## Friend Functions

Two friend functions are implemented:

- `savingsToCurrent()` – Transfers money from Savings Account to Current Account.
- `currentToSavings()` – Transfers money from Current Account to Savings Account.

These functions access the private data members of both account classes.

## File Handling

The application uses `ledger.txt` to store transaction details.

Each transaction records:

- Transaction date
- Sender account number
- Receiver account number
- Transfer amount
- Transaction status
- Transaction message

Both successful and failed transactions are recorded.

## Future Improvements

- Support multiple customer accounts.
- Store account balances permanently.
- Add customer login and authentication.
- Generate downloadable account statements.
- Add a graphical user interface.
- Implement complete exception handling.

## Limitations

- Account balances reset when the application restarts.
- Daily transfer counters are maintained in memory.
- The application is an educational prototype, not a real banking system.

## Conclusion

This project demonstrates how C++ OOP concepts and file handling can be combined to develop a basic banking transaction management system. It provides practical understanding of friend functions, classes, constructors, and transaction record management.

---

**Project Type:** College Academic Project  
**Domain:** Banking Applications  
**Language:** C++  
**Application:** Console-Based Banking System