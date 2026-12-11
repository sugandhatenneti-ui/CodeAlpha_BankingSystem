# CodeAlpha Banking System (C++)

**CodeAlpha Virtual Internship – Task 4**

## Project Overview
A simple, menu-driven **console banking application** written in C++. Users can create accounts, deposit and withdraw money, check balances, view account details and see transaction history. All data is saved in text files, so nothing is lost when the program is closed.

> ⚠️ This is an **educational project**. It is **not** a real banking-grade secure application (no passwords, no encryption).

## Objectives
- Practise C++ basics: functions, `struct`, `vector`, loops, `switch`, strings.
- Learn file handling with `ifstream` and `ofstream`.
- Learn input validation so the program does not crash on wrong input.
- Build a complete, working project that can be uploaded to GitHub.

## Features
- Create account (unique, auto-generated account number starting at 100001)
- Deposit money (positive amounts only)
- Withdraw money (cannot exceed balance, no zero/negative amounts)
- Check balance
- View account details
- Transaction history (type, amount, balance after each transaction)
- Permanent storage in `accounts.txt` and `transactions.txt`
- Validation: empty names, bad numbers, invalid account numbers, invalid menu choices, letters instead of numbers

## Technologies Used
- C++ (C++11 or newer)
- Standard library: `iostream`, `fstream`, `sstream`, `string`, `vector`, `iomanip`, `cmath`
- Compiler: g++ (GCC) / MinGW / MSVC / Clang

## How the Banking System Works
1. When the program starts, `loadAccounts()` reads `accounts.txt` into a `vector<Account>`.
2. The main menu appears. The user picks an option (1–7).
3. The chosen function runs (for example `depositMoney()`).
4. After any change, the account file is rewritten and the transaction is appended to `transactions.txt`.
5. The program returns to the main menu until the user chooses **7. Exit**.

Each account is stored in a `struct`:

```cpp
struct Account {
    int    accountNumber;
    string name;
    double balance;
};
```

## File Handling Explained
| File | Purpose | Line format |
|------|---------|-------------|
| `accounts.txt` | Stores every account | `accountNumber\|name\|balance` |
| `transactions.txt` | Stores every transaction | `accountNumber\|type\|amount\|balanceAfter` |

Example `accounts.txt`:
```
100001|Sugandha|6000.00
```
Example `transactions.txt`:
```
100001|Initial Deposit|5000.00|5000.00
100001|Deposit|1500.00|6500.00
100001|Withdrawal|500.00|6000.00
```

- `ofstream` (write) is used by `saveAccounts()`. It rewrites the whole accounts file.
- `ofstream` with `ios::app` (append) is used by `recordTransaction()`. It adds one new line without deleting old ones.
- `ifstream` (read) is used by `loadAccounts()` and `transactionHistory()`.
- The `|` character separates values, so names with spaces (like "Raj Kumar") work correctly. That is why names cannot contain `|`.

## Important Functions Explained
| Function | What it does (step by step) |
|----------|----------------------------|
| `mainMenu()` | Shows the menu in a loop, reads the choice, validates it, uses `switch` to call the right function, stops on option 7. |
| `createAccount()` | Asks for name → checks it is not empty → asks initial deposit (must be positive) → generates a unique account number → saves account → records first transaction → prints success message. |
| `depositMoney()` | Asks account number → checks it exists → asks amount (positive only) → adds to balance → saves files → shows new balance. |
| `withdrawMoney()` | Asks account number → checks it exists → asks amount → rejects if amount is more than balance → subtracts → saves files → shows remaining balance. |
| `checkBalance()` | Asks account number → verifies → shows name, number and balance. |
| `displayAccountDetails()` | Asks account number → shows name, number and current balance. |
| `transactionHistory()` | Asks account number → reads `transactions.txt` line by line → prints only lines of that account as a table. |
| `saveAccounts()` | Writes all accounts from the vector to `accounts.txt`. |
| `loadAccounts()` | Reads `accounts.txt`, splits each line at `\|`, and fills the vector. Creates empty files on first run. |
| `recordTransaction()` | Appends one transaction line to `transactions.txt`. |
| `generateAccountNumber()` | Finds the highest existing number and adds 1, so numbers never repeat. |
| `readLine()` / `readAmount()` / `readAccountIndex()` | Safe input helpers. They read a whole line and check it, so typing letters will not crash the program. |

## Sample Output

```
========== BANKING SYSTEM ==========
1. Create New Account
2. Deposit Money
3. Withdraw Money
4. Check Balance
5. View Account Details
6. Transaction History
7. Exit
====================================
Enter your choice: 1

====================================
  CREATE NEW ACCOUNT
====================================
Enter Full Name: Sugandha
Enter Initial Deposit (Rs.): 5000

Account Created Successfully!

Account Holder  : Sugandha
Account Number  : 100001
Initial Balance : Rs. 5000.00
====================================
```

Transaction history:
```
Account Holder: Sugandha  (Account No: 100001)

No.  Type                Amount (Rs.)     Balance (Rs.)
------------------------------------------------------
1    Initial Deposit          5000.00           5000.00
2    Deposit                  1500.00           6500.00
3    Withdrawal                500.00           6000.00
====================================
```

## How to Compile and Run
Open a terminal inside the `CodeAlpha_BankingSystem` folder.

**Linux / macOS / Windows (MinGW):**
```bash
g++ -std=c++11 -Wall -o banking main.cpp
./banking          # on Windows: banking.exe
```
**Important:** run the program from inside the project folder so it finds `accounts.txt` and `transactions.txt`. (If they are missing, the program creates them.)

## Test Cases
(Test the program in this order. Account number 100001 is the first account created.)

| # | Test | Input | Expected Output |
|---|------|-------|-----------------|
| 1 | Create new account | Menu `1`, name `Sugandha`, deposit `5000` | "Account Created Successfully!", account number 100001, balance Rs. 5000.00 |
| 2 | Deposit successfully | Menu `2`, account `100001`, amount `1500` | "Deposit Successful!", updated balance Rs. 6500.00 |
| 3 | Withdraw successfully | Menu `3`, account `100001`, amount `500` | "Withdrawal Successful!", remaining balance Rs. 6000.00 |
| 4 | Withdraw more than balance | Menu `3`, account `100001`, amount `99999` | "Error: Insufficient balance!" and balance stays Rs. 6000.00 |
| 5 | Check balance | Menu `4`, account `100001` | Shows name Sugandha, account 100001, balance Rs. 6000.00 |
| 6 | Invalid account number | Menu `4`, account `999999` | "Error: Account number 999999 does not exist." |
| 6b | Non-numeric account number | Menu `4`, account `abc` | "Error: Invalid account number. Please enter digits only." |
| 7 | View transaction history | Menu `6`, account `100001` | Table with Initial Deposit, Deposit, Withdrawal and balances |
| 8 | Close and restart | Menu `7`, run program again, menu `5`, account `100001` | Account still exists with balance Rs. 6000.00 |
| 9 | Invalid menu input | Enter `abc`, then `9` | "Invalid input!" and "Invalid choice!" messages, menu appears again |
| 10 | Empty name | Menu `1`, press Enter | "Error: Name cannot be empty." |
| 11 | Negative/zero deposit | Menu `2`, account `100001`, amount `-5` | "Error: Amount must be greater than zero." |

## Future Improvements
- PIN / password for each account
- Transfer money between accounts
- Delete or close an account
- Date and time in transaction history
- Admin login and account list
- Use classes (OOP) instead of only structs
- Encrypt stored data and add a database

## Conclusion
This project shows how a real-life application can be built with basic C++ concepts. It uses functions, structures, vectors, validation and file handling to create a working banking system that remembers its data. It is a good base for learning and can be extended with many more features.

## Project Structure
```
CodeAlpha_BankingSystem/
├── main.cpp
├── accounts.txt
├── transactions.txt
└── README.md
```
