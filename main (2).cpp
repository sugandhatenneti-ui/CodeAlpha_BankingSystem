// ============================================================
//  CodeAlpha Virtual Internship - Task 4
//  Banking System Using C++  (Educational Console Project)
//
//  Features : Create account, deposit, withdraw, check balance,
//             view account details, transaction history.
//  Storage  : accounts.txt and transactions.txt (permanent)
//
//  NOTE: This is a learning project. It is NOT a real
//        banking-grade secure application.
// ============================================================

#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>
#include <cmath>
#include <cstdlib>

using namespace std;

// ---------------------- Structure -------------------------------
struct Account {
    int    accountNumber;
    string name;
    double balance;
};

// ---------------------- Global data -----------------------------
vector<Account> accounts;                       // all accounts in memory
const string ACCOUNTS_FILE     = "accounts.txt";
const string TRANSACTIONS_FILE = "transactions.txt";
const int    FIRST_ACCOUNT_NO  = 100001;        // first account number
const double MAX_AMOUNT        = 100000000.0;   // upper limit for one amount

// ---------------------- Function declarations -------------------
void   printLine();
void   printHeader(const string &title);
string trim(const string &text);
string readLine(const string &prompt);
bool   readAmount(const string &prompt, double &amount);
int    readAccountIndex();
int    findAccount(int accountNumber);
int    generateAccountNumber();
void   saveAccounts();
void   loadAccounts();
void   recordTransaction(int accNo, const string &type, double amount, double balanceAfter);
void   createAccount();
void   depositMoney();
void   withdrawMoney();
void   checkBalance();
void   displayAccountDetails();
void   transactionHistory();
void   mainMenu();

// ---------------------- Small helper functions ------------------

void printLine() {
    cout << "====================================" << endl;
}

void printHeader(const string &title) {
    cout << endl;
    printLine();
    cout << "  " << title << endl;
    printLine();
}

// Removes spaces/tabs from the start and end of a string.
string trim(const string &text) {
    const string spaces = " \t\r\n";
    size_t start = text.find_first_not_of(spaces);
    if (start == string::npos) return "";
    size_t end = text.find_last_not_of(spaces);
    return text.substr(start, end - start + 1);
}

// Shows a message, reads a whole line, and returns it.
// If input is closed (Ctrl+D / end of file), the program exits safely.
string readLine(const string &prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        cout << endl << "Input closed. Exiting program. Goodbye!" << endl;
        exit(0);   // data is already saved after every operation
    }
    return trim(line);
}

// Reads a money amount. Returns false (and prints an error)
// if the input is not a valid positive number.
bool readAmount(const string &prompt, double &amount) {
    string text = readLine(prompt);
    istringstream iss(text);
    double value;
    char extra;

    if (text.empty() || !(iss >> value) || (iss >> extra) || !isfinite(value)) {
        cout << "Error: Please enter a valid number (example: 1500 or 250.50)." << endl;
        return false;
    }
    value = round(value * 100.0) / 100.0;   // keep 2 decimal places
    if (value <= 0) {
        cout << "Error: Amount must be greater than zero." << endl;
        return false;
    }
    if (value > MAX_AMOUNT) {
        cout << "Error: Amount is too large (maximum Rs. 100000000)." << endl;
        return false;
    }
    amount = value;
    return true;
}

// Searches the vector for an account number.
// Returns its position (index) or -1 if not found.
int findAccount(int accountNumber) {
    for (size_t i = 0; i < accounts.size(); i++) {
        if (accounts[i].accountNumber == accountNumber) return (int)i;
    }
    return -1;
}

// Asks the user for an account number and verifies it exists.
// Returns the index in the vector, or -1 if invalid / not found.
int readAccountIndex() {
    string text = readLine("Enter Account Number: ");
    istringstream iss(text);
    int accNo;
    char extra;

    if (text.empty() || !(iss >> accNo) || (iss >> extra) || accNo <= 0) {
        cout << "Error: Invalid account number. Please enter digits only." << endl;
        return -1;
    }
    int index = findAccount(accNo);
    if (index == -1) {
        cout << "Error: Account number " << accNo << " does not exist." << endl;
    }
    return index;
}

// Creates a new, unique account number (never repeats).
int generateAccountNumber() {
    int highest = FIRST_ACCOUNT_NO - 1;
    for (size_t i = 0; i < accounts.size(); i++) {
        if (accounts[i].accountNumber > highest) highest = accounts[i].accountNumber;
    }
    int newNumber = highest + 1;
    while (findAccount(newNumber) != -1) newNumber++;   // extra safety check
    return newNumber;
}

// ---------------------- File handling ---------------------------

// Writes ALL accounts to accounts.txt (format: number|name|balance)
void saveAccounts() {
    ofstream file(ACCOUNTS_FILE.c_str());
    if (!file) {
        cout << "Error: Could not save to " << ACCOUNTS_FILE << endl;
        return;
    }
    for (size_t i = 0; i < accounts.size(); i++) {
        file << accounts[i].accountNumber << "|"
             << accounts[i].name << "|"
             << fixed << setprecision(2) << accounts[i].balance << endl;
    }
    file.close();
}

// Reads accounts.txt when the program starts.
void loadAccounts() {
    accounts.clear();
    ifstream file(ACCOUNTS_FILE.c_str());
    if (!file) {
        // First run: create empty files so they exist.
        ofstream newAcc(ACCOUNTS_FILE.c_str(), ios::app);
        ofstream newTr(TRANSACTIONS_FILE.c_str(), ios::app);
        return;
    }
    string line;
    while (getline(file, line)) {
        line = trim(line);
        if (line.empty()) continue;

        istringstream iss(line);
        string numberText, name, balanceText;
        if (!getline(iss, numberText, '|') ||
            !getline(iss, name, '|') ||
            !getline(iss, balanceText)) {
            continue;   // skip damaged line
        }
        Account acc;
        acc.accountNumber = atoi(numberText.c_str());
        acc.name = name;
        acc.balance = atof(balanceText.c_str());
        if (acc.accountNumber > 0 && findAccount(acc.accountNumber) == -1) {
            accounts.push_back(acc);   // also prevents duplicates from file
        }
    }
    file.close();
}

// Adds ONE line to transactions.txt (format: accNo|type|amount|balanceAfter)
void recordTransaction(int accNo, const string &type, double amount, double balanceAfter) {
    ofstream file(TRANSACTIONS_FILE.c_str(), ios::app);   // app = append
    if (!file) {
        cout << "Warning: Could not write to " << TRANSACTIONS_FILE << endl;
        return;
    }
    file << accNo << "|" << type << "|"
         << fixed << setprecision(2) << amount << "|" << balanceAfter << endl;
    file.close();
}

// ---------------------- Main features ---------------------------

void createAccount() {
    printHeader("CREATE NEW ACCOUNT");

    string name = readLine("Enter Full Name: ");
    if (name.empty()) {
        cout << "Error: Name cannot be empty." << endl;
        return;
    }
    if (name.find('|') != string::npos) {
        cout << "Error: Name cannot contain the '|' character." << endl;
        return;
    }
    if (name.length() > 50) {
        cout << "Error: Name is too long (maximum 50 characters)." << endl;
        return;
    }

    double deposit;
    if (!readAmount("Enter Initial Deposit (Rs.): ", deposit)) {
        cout << "Account was NOT created." << endl;
        return;
    }

    Account acc;
    acc.accountNumber = generateAccountNumber();
    acc.name = name;
    acc.balance = deposit;
    accounts.push_back(acc);

    saveAccounts();
    recordTransaction(acc.accountNumber, "Initial Deposit", deposit, acc.balance);

    cout << endl << "Account Created Successfully!" << endl << endl;
    cout << "Account Holder  : " << acc.name << endl;
    cout << "Account Number  : " << acc.accountNumber << endl;
    cout << "Initial Balance : Rs. " << fixed << setprecision(2) << acc.balance << endl;
    printLine();
}

void depositMoney() {
    printHeader("DEPOSIT MONEY");

    int index = readAccountIndex();
    if (index == -1) return;

    double amount;
    if (!readAmount("Enter Deposit Amount (Rs.): ", amount)) return;

    if (accounts[index].balance + amount > MAX_AMOUNT * 10) {
        cout << "Error: Balance limit exceeded." << endl;
        return;
    }

    accounts[index].balance += amount;
    saveAccounts();
    recordTransaction(accounts[index].accountNumber, "Deposit", amount, accounts[index].balance);

    cout << endl << "Deposit Successful!" << endl;
    cout << "Deposited       : Rs. " << fixed << setprecision(2) << amount << endl;
    cout << "Updated Balance : Rs. " << accounts[index].balance << endl;
    printLine();
}

void withdrawMoney() {
    printHeader("WITHDRAW MONEY");

    int index = readAccountIndex();
    if (index == -1) return;

    double amount;
    if (!readAmount("Enter Withdrawal Amount (Rs.): ", amount)) return;

    if (amount > accounts[index].balance) {
        cout << "Error: Insufficient balance!" << endl;
        cout << "Available Balance: Rs. " << fixed << setprecision(2)
             << accounts[index].balance << endl;
        return;
    }

    accounts[index].balance -= amount;
    saveAccounts();
    recordTransaction(accounts[index].accountNumber, "Withdrawal", amount, accounts[index].balance);

    cout << endl << "Withdrawal Successful!" << endl;
    cout << "Withdrawn         : Rs. " << fixed << setprecision(2) << amount << endl;
    cout << "Remaining Balance : Rs. " << accounts[index].balance << endl;
    printLine();
}

void checkBalance() {
    printHeader("CHECK BALANCE");

    int index = readAccountIndex();
    if (index == -1) return;

    cout << endl;
    cout << "Account Holder    : " << accounts[index].name << endl;
    cout << "Account Number    : " << accounts[index].accountNumber << endl;
    cout << "Available Balance : Rs. " << fixed << setprecision(2)
         << accounts[index].balance << endl;
    printLine();
}

void displayAccountDetails() {
    printHeader("ACCOUNT DETAILS");

    int index = readAccountIndex();
    if (index == -1) return;

    cout << endl;
    cout << "Account Holder  : " << accounts[index].name << endl;
    cout << "Account Number  : " << accounts[index].accountNumber << endl;
    cout << "Current Balance : Rs. " << fixed << setprecision(2)
         << accounts[index].balance << endl;
    printLine();
}

void transactionHistory() {
    printHeader("TRANSACTION HISTORY");

    int index = readAccountIndex();
    if (index == -1) return;

    int accNo = accounts[index].accountNumber;
    ifstream file(TRANSACTIONS_FILE.c_str());
    if (!file) {
        cout << "No transactions found." << endl;
        return;
    }

    cout << endl << "Account Holder: " << accounts[index].name
         << "  (Account No: " << accNo << ")" << endl << endl;
    cout << left << setw(5) << "No." << setw(18) << "Type"
         << right << setw(14) << "Amount (Rs.)" << setw(18) << "Balance (Rs.)" << endl;
    cout << "------------------------------------------------------" << endl;

    string line;
    int count = 0;
    while (getline(file, line)) {
        istringstream iss(trim(line));
        string accText, type, amountText, balanceText;
        if (!getline(iss, accText, '|') || !getline(iss, type, '|') ||
            !getline(iss, amountText, '|') || !getline(iss, balanceText)) {
            continue;
        }
        if (atoi(accText.c_str()) != accNo) continue;   // other account

        count++;
        cout << left << setw(5) << count << setw(18) << type
             << right << fixed << setprecision(2)
             << setw(14) << atof(amountText.c_str())
             << setw(18) << atof(balanceText.c_str()) << endl;
    }
    file.close();

    if (count == 0) cout << "No transactions found for this account." << endl;
    printLine();
}

// ---------------------- Main menu -------------------------------

void mainMenu() {
    bool running = true;
    while (running) {
        cout << endl;
        cout << "========== BANKING SYSTEM ==========" << endl;
        cout << "1. Create New Account" << endl;
        cout << "2. Deposit Money" << endl;
        cout << "3. Withdraw Money" << endl;
        cout << "4. Check Balance" << endl;
        cout << "5. View Account Details" << endl;
        cout << "6. Transaction History" << endl;
        cout << "7. Exit" << endl;
        cout << "====================================" << endl;

        string text = readLine("Enter your choice: ");
        istringstream iss(text);
        int choice;
        char extra;

        if (text.empty() || !(iss >> choice) || (iss >> extra)) {
            cout << "Error: Invalid input! Please enter a number from 1 to 7." << endl;
            continue;
        }

        switch (choice) {
            case 1: createAccount();         break;
            case 2: depositMoney();          break;
            case 3: withdrawMoney();         break;
            case 4: checkBalance();          break;
            case 5: displayAccountDetails(); break;
            case 6: transactionHistory();    break;
            case 7:
                saveAccounts();
                cout << endl << "Thank you for using the Banking System. Goodbye!" << endl;
                running = false;
                break;
            default:
                cout << "Error: Invalid choice! Please enter a number from 1 to 7." << endl;
        }
    }
}

int main() {
    loadAccounts();     // read saved accounts from file
    mainMenu();         // show menu until user exits
    return 0;
}