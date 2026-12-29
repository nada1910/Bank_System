# Bank System

A console-based bank management system written in C. Bank employees log in and manage customer accounts and transactions, with all data stored in plain text files. Built as a team project for CSE126, Faculty of Engineering, Alexandria University.

## Features

| # | Option | What it does |
|---|--------|--------------|
| 0 | Add | Creates an account with a 10-digit number and validated details |
| 1 | Delete | Deletes an account, only if its balance is 0 |
| 2 | Modify | Updates the name, email and mobile number |
| 3 | Search | Finds an account by account number |
| 4 | Advanced Search | Lists all accounts whose name contains a keyword |
| 5 | Change Status | Activates or deactivates an account |
| 6 | Withdraw | Takes money from an active account |
| 7 | Deposit | Adds money to an active account |
| 8 | Transfer | Moves money between two active accounts |
| 9 | Report | Shows the last 5 transactions and the current balance |
| 10 | Print | Lists all accounts sorted by name, balance, date opened or status |
| 11 | Delete Multiple | Deletes zero-balance accounts by opening date, or old inactive ones |
| 12 | Quit | Exits the program |

## Rules and limits

- Withdrawals: up to $10,000 per transaction and $50,000 per day.
- Deposits: up to $10,000 per transaction.
- Transfers: the sender needs enough balance, and the two accounts must be different.
- Withdraw, deposit and transfer work only on existing, active accounts.
- Changes are saved only after you confirm with `Y`.
- "Delete inactive accounts" removes accounts that are inactive, have a zero balance and were opened at least 3 months ago.

## Getting started

### Requirements

- Windows (the program uses `windows.h` for console colors)
- GCC (MinGW) or Code::Blocks

### Build and run

With Code::Blocks, open `finall.cbp` and choose **Build and Run**.

From a terminal:

```bash
gcc main.c bankSystem.c -I. -o bank
bank.exe
```

Run the program from the folder that contains the data files.

### Login

Usernames and passwords are read from `users.txt`. For a demo, use `aaa` / `123a`.

## How to use

After login, the menu appears. Type the number of an option and press Enter, then follow the prompts. Operations that change account data ask `Do you want to save (Y/N)` before writing anything.

Example: depositing money

```
Please select one of these options: 7
Enter the account number: 9700000002
Enter the amount of money you want to deposit: 900
Do you want to save (Y/N): y
The transaction is saved successfully
```

## Operations in detail

### Account management

- **Add:** asks for account number, name, email, mobile and opening balance, repeating a prompt until the input is valid. The account number must be new. The opening month and year come from the system date, the status starts as `active`, and an empty transaction file is created.
- **Delete:** finds the account, checks that its balance is 0, then removes both its record and its transaction file.
- **Modify:** replaces the name, email and mobile number. The account number, balance, date and status stay the same.
- **Change Status:** enter `1` to activate or `0` to deactivate.
- **Delete Multiple:** choose `1` to delete zero-balance accounts opened in a given month and year, or `2` to delete inactive zero-balance accounts opened at least 3 months ago. This option deletes immediately, without asking to save.

### Search and listing

- **Search:** takes an account number and shows the full record, with the status in green (active) or red (inactive).
- **Advanced Search:** takes a name or part of a name, ignores letter case, and shows every match.
- **Print:** lists all accounts in the order you choose:

| Choice | Order |
|--------|-------|
| 1 | Name, A to Z |
| 2 | Balance, lowest first |
| 3 | Date opened, oldest first |
| 4 | Status, active first |

### Transactions

- **Withdraw:** checks the account, its status, the amount, the balance and the daily total (from today's `W` lines in the transaction file).
- **Deposit:** checks the account, its status and the amount.
- **Transfer:** checks the sender and its balance, then the receiver. It records `TT` in the sender's file and `RF` in the receiver's.
- **Report:** shows the last 5 transactions, oldest of them first, then the current balance, and notes if the account is inactive.

## Input validation

| Field | Rule |
|-------|------|
| Account number | Exactly 10 digits |
| Name | Letters and spaces |
| Email | No spaces; needs `@` followed later by `.` |
| Mobile | Exactly 11 digits |
| Amount | Digits with an optional decimal point, no negative values |

## Project structure

```
├── main.c          # Entry point: login, then the menu loop
├── Bank.h          # Structs and function prototypes
├── bankSystem.c    # All function implementations
├── finall.cbp      # Code::Blocks project
├── users.txt       # Login credentials (sample data)
├── accounts.txt    # Account records (sample data)
└── <account>.txt   # One transaction history file per account
```

## Data formats

The system shares two structs, `dateOpened` (month, year) and `info` (one account), and three kinds of files.

**`users.txt`**: `username password`

**`accounts.txt`**: one account per line

```
accountNumber,name,email,balance,mobile,month-year,status
9700000001,John Roberto,j.roberto@outlook.com,100,01009700001,12-2008,active
```

**`<accountNumber>.txt`**: one transaction per line

| Code | Meaning | Example |
|------|---------|---------|
| `D` | Deposit | `D:900.00` |
| `W` | Withdrawal (with date) | `W:9.00  28/12/2025` |
| `TT` | Transfer sent | `TT:90.00` |
| `RF` | Transfer received | `RF:90.00` |

## Function reference

| Function | Purpose |
|----------|---------|
| `login()` | Checks the username and password |
| `menu()` | Shows the options and calls the chosen one |
| `quit()` | Exits the program |
| `LOAD(index)` | Returns the account on a given line of `accounts.txt` |
| `Search(flag, number)` | Returns the account's line index, or a negative value. `flag = 0` is for use by other functions; `flag = 1` also prints the record |
| `Save(...)` | Asks for confirmation and writes updated balances through a temporary file |
| `advancedSearch()` | Searches by name |
| `Report()` / `PRINT()` | Transaction report / sorted account list |
| `sortByName`, `sortByBalance`, `sortByDateOpened`, `sortByStatus` | Return a sorted array of accounts (`qsort` for names, bubble sort for the others) |
| `addAccount`, `Delete`, `modifyAccount`, `changeStatus` | Account management |
| `withdraw`, `deposit`, `transfer` | Transactions |
| `dailyLimit(number, amount)` | Enforces the $50,000 daily withdrawal limit |
| `deletemultiple()` | Bulk deletion |
| `checkEmail`, `onlyDigit`, `checkLength`, `validateBalance` | Input checks |
| `trim`, `strtolower`, `printDate`, `gettoday` | String and date helpers |

## Team

| Member | Responsibilities | Files used |
|--------|------------------|------------|
| Mahmoud Ehab | Login, Load, Menu, Quit, Delete Multiple | `users.txt`, `accounts.txt` |
| Farah Elsaid | Search, Advanced Search, Report, Print, Save | `accounts.txt`, `<account>.txt` |
| Nada Mohamed | Add, Delete, Modify, Change Status | `accounts.txt`, `<account>.txt` |
| Amr Farouk | Daily Limit, Withdraw, Deposit, Transfer | `<account>.txt` |

### How we worked together

- We agreed on the 2 structs and 3 file types at the start, so everyone could build on them.
- We used standard parameters, and asked the responsible member before using a function or parameter we didn't write.
- Before any transaction, we check that the account number is valid and the account is active.

## Known limitations

- Emails with a dot before the `@` (such as `j.roberto@outlook.com`) are rejected by Add and Modify.
- Entering only `.` as an amount can crash the program.
- Passwords are stored as plain text.
- Data is kept in text files, so only one user should run the program at a time.
