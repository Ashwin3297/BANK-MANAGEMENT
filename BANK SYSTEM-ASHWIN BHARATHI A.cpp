#include <bits/stdc++.h>

using namespace std;
string currentTimestamp() {
    time_t now = time(nullptr);
    char buf[20];
    strftime(buf, sizeof(buf), "%Y-%m-%d %H:%M:%S", localtime(&now));
    return string(buf);
}

void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
string trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end   = s.find_last_not_of(" \t\r\n");
    return (start == string::npos) ? "" : s.substr(start, end - start + 1);
}
struct Account {
    int         id;
    string      name;
    string      phone;
    string      pin;       
    double      balance;
    string      createdAt;
    string serialize() const {
        ostringstream oss;
        oss << id << "|" << name << "|" << phone << "|"
            << pin << "|" << fixed << setprecision(2) << balance
            << "|" << createdAt;
        return oss.str();
    }
    static Account deserialize(const string& line) {
        Account a;
        istringstream iss(line);
        string token;

        getline(iss, token, '|'); a.id        = stoi(token);
        getline(iss, token, '|'); a.name      = token;
        getline(iss, token, '|'); a.phone     = token;
        getline(iss, token, '|'); a.pin       = token;
        getline(iss, token, '|'); a.balance   = stod(token);
        getline(iss, token, '|'); a.createdAt = token;

        return a;
    }
};
struct TxRecord {
    int    accountId;
    string type;       
    double amount;
    double balAfter;
    string timestamp;

    string serialize() const {
        ostringstream oss;
        oss << accountId << "|" << type << "|"
            << fixed << setprecision(2) << amount << "|"
            << fixed << setprecision(2) << balAfter << "|"
            << timestamp;
        return oss.str();
    }

    static TxRecord deserialize(const string& line) {
        TxRecord t;
        istringstream iss(line);
        string token;

        getline(iss, token, '|'); t.accountId = stoi(token);
        getline(iss, token, '|'); t.type      = token;
        getline(iss, token, '|'); t.amount    = stod(token);
        getline(iss, token, '|'); t.balAfter  = stod(token);
        getline(iss, token, '|'); t.timestamp = token;

        return t;
    }
};
const string ACCOUNTS_FILE = "accounts.dat";
const string TX_FILE       = "transactions.dat";
const string COUNTER_FILE  = "counter.dat";
int loadNextId() {
    ifstream f(COUNTER_FILE);
    int id = 1001;
    if (f.is_open()) f >> id;
    return id;
}

void saveNextId(int id) {
    ofstream f(COUNTER_FILE);
    f << id;
}

vector<Account> loadAccounts() {
    vector<Account> accounts;
    ifstream f(ACCOUNTS_FILE);
    string line;
    while (getline(f, line)) {
        line = trim(line);
        if (!line.empty()) accounts.push_back(Account::deserialize(line));
    }
    return accounts;
}

void saveAccounts(const vector<Account>& accounts) {
    ofstream f(ACCOUNTS_FILE);
    for (const auto& a : accounts)
        f << a.serialize() << "\n";
}

void appendTransaction(const TxRecord& tx) {
    ofstream f(TX_FILE, ios::app);
    f << tx.serialize() << "\n";
}

vector<TxRecord> loadTransactions(int accountId) {
    vector<TxRecord> result;
    ifstream f(TX_FILE);
    string line;
    while (getline(f, line)) {
        line = trim(line);
        if (line.empty()) continue;
        TxRecord t = TxRecord::deserialize(line);
        if (t.accountId == accountId) result.push_back(t);
    }
    return result;
}
void printBanner() {
    cout << "\n";
    cout << "  ╔══════════════════════════════════════════╗\n";
    cout << "  ║        HORIZON BANK — MANAGEMENT         ║\n";
    cout << "  ║          Console Banking System          ║\n";
    cout << "  ╚══════════════════════════════════════════╝\n\n";
}

void printDivider() {
    cout << "  ─────────────────────────────────────────\n";
}

void printSuccess(const string& msg) {
    cout << "\n  ✔  " << msg << "\n";
}

void printError(const string& msg) {
    cout << "\n  ✖  " << msg << "\n";
}
void createAccount(vector<Account>& accounts, int& nextId) {
    clearScreen();
    printBanner();
    cout << "  [ Open New Account ]\n";
    printDivider();

    Account a;
    a.id = nextId++;
    saveNextId(nextId);

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout << "  Full name   : ";
    getline(cin, a.name);
    a.name = trim(a.name);
    if (a.name.empty()) { printError("Name cannot be blank."); pauseScreen(); return; }

    cout << "  Phone no.   : ";
    getline(cin, a.phone);
    a.phone = trim(a.phone);

    string pin1, pin2;
    cout << "  Set PIN (4 digits) : ";
    cin >> pin1;
    cout << "  Confirm PIN        : ";
    cin >> pin2;

    if (pin1 != pin2 || pin1.length() != 4) {
        printError("PINs don't match or aren't 4 digits. Account not created.");
        pauseScreen();
        return;
    }
    a.pin = pin1;

    cout << "\n  Opening deposit (min ₹500): ₹";
    double dep;
    cin >> dep;
    if (dep < 500) {
        printError("Minimum opening deposit is ₹500.");
        pauseScreen();
        return;
    }

    a.balance   = dep;
    a.createdAt = currentTimestamp();

    accounts.push_back(a);
    saveAccounts(accounts);

    TxRecord tx { a.id, "OPEN", dep, dep, a.createdAt };
    appendTransaction(tx);

    printDivider();
    printSuccess("Account created! Your Account ID is: " + to_string(a.id));
    pauseScreen();
}

Account* loginAccount(vector<Account>& accounts) {
    int id; string pin;

    cout << "\n  Account ID : ";
    cin >> id;
    cout << "  PIN        : ";
    cin >> pin;

    for (auto& a : accounts) {
        if (a.id == id && a.pin == pin) return &a;
    }
    return nullptr;
}
void deposit(Account& acc, vector<Account>& accounts) {
    cout << "\n  Current balance: ₹" << fixed << setprecision(2) << acc.balance;
    cout << "\n  Deposit amount : ₹";
    double amt; cin >> amt;

    if (amt <= 0) { printError("Enter a positive amount."); return; }

    acc.balance += amt;
    saveAccounts(accounts);

    TxRecord tx { acc.id, "DEPOSIT", amt, acc.balance, currentTimestamp() };
    appendTransaction(tx);

    printSuccess("₹" + to_string((int)amt) + " deposited. New balance: ₹"
                 + to_string(acc.balance));
}
void withdraw(Account& acc, vector<Account>& accounts) {
    cout << "\n  Current balance  : ₹" << fixed << setprecision(2) << acc.balance;
    cout << "\n  Withdraw amount  : ₹";
    double amt; cin >> amt;

    if (amt <= 0)           { printError("Enter a positive amount."); return; }
    if (amt > acc.balance)  { printError("Insufficient funds.");       return; }
    if (acc.balance - amt < 500) {
        printError("Cannot withdraw — must keep minimum balance of ₹500.");
        return;
    }

    acc.balance -= amt;
    saveAccounts(accounts);

    TxRecord tx { acc.id, "WITHDRAW", amt, acc.balance, currentTimestamp() };
    appendTransaction(tx);

    printSuccess("₹" + to_string((int)amt) + " withdrawn. Remaining: ₹"
                 + to_string(acc.balance));
}

void miniStatement(const Account& acc) {
    auto txns = loadTransactions(acc.id);

    cout << "\n  [ Last 5 Transactions for Account " << acc.id << " ]\n";
    printDivider();
    cout << left
         << setw(12) << "Type"
         << setw(12) << "Amount"
         << setw(12) << "Balance"
         << "Date/Time\n";
    printDivider();

    int start = max(0, (int)txns.size() - 5);
    for (int i = start; i < (int)txns.size(); i++) {
        const auto& t = txns[i];
        cout << "  "
             << left  << setw(12) << t.type
             << right << setw(8)  << fixed << setprecision(2) << t.amount << "   "
             << right << setw(8)  << fixed << setprecision(2) << t.balAfter << "   "
             << t.timestamp << "\n";
    }

    if (txns.empty()) cout << "  No transactions yet.\n";
    printDivider();
}
void accountDashboard(Account& acc, vector<Account>& accounts) {
    while (true) {
        clearScreen();
        printBanner();
        cout << "  Welcome, " << acc.name << "   (ID: " << acc.id << ")\n";
        cout << "  Balance: ₹" << fixed << setprecision(2) << acc.balance << "\n";
        printDivider();
        cout << "  1. Deposit\n";
        cout << "  2. Withdraw\n";
        cout << "  3. Balance Inquiry\n";
        cout << "  4. Mini Statement\n";
        cout << "  5. Logout\n";
        printDivider();
        cout << "  Choice: ";

        int ch; cin >> ch;

        switch (ch) {
            case 1: deposit(acc, accounts);       pauseScreen(); break;
            case 2: withdraw(acc, accounts);      pauseScreen(); break;
            case 3:
                cout << "\n  Account : " << acc.name << " (" << acc.id << ")\n";
                cout << "  Balance : ₹" << fixed << setprecision(2) << acc.balance << "\n";
                pauseScreen();
                break;
            case 4: miniStatement(acc);           pauseScreen(); break;
            case 5: return;
            default: printError("Invalid option."); pauseScreen();
        }
    }
}
void listAllAccounts(const vector<Account>& accounts) {
    clearScreen();
    printBanner();
    cout << "  [ All Registered Accounts ]\n";
    printDivider();
    cout << left
         << setw(8)  << "ID"
         << setw(22) << "Name"
         << setw(14) << "Phone"
         << "Balance\n";
    printDivider();

    for (const auto& a : accounts) {
        cout << "  "
             << left << setw(8)  << a.id
             << left << setw(22) << a.name
             << left << setw(14) << a.phone
             << "₹" << fixed << setprecision(2) << a.balance << "\n";
    }

    if (accounts.empty()) cout << "  No accounts on file.\n";
    printDivider();
    pauseScreen();
}
void deleteAccount(vector<Account>& accounts) {
    cout << "\n  Account ID to close: ";
    int id; cin >> id;

    auto it = find_if(accounts.begin(), accounts.end(),
                      [id](const Account& a){ return a.id == id; });

    if (it == accounts.end()) {
        printError("Account not found.");
        return;
    }

    cout << "  Confirm closing account for '" << it->name << "'? (y/n): ";
    char c; cin >> c;
    if (c == 'y' || c == 'Y') {
        accounts.erase(it);
        saveAccounts(accounts);
        printSuccess("Account closed and removed from records.");
    } else {
        cout << "\n  Cancelled.\n";
    }
}
void adminPanel(vector<Account>& accounts) {
    string user, pass;
    cout << "\n  Admin username : "; cin >> user;
    cout << "  Admin password : "; cin >> pass;

    if (user != "admin" || pass != "bank@123") {
        printError("Wrong credentials.");
        pauseScreen();
        return;
    }

    while (true) {
        clearScreen();
        printBanner();
        cout << "  [ Admin Panel ]\n";
        printDivider();
        cout << "  1. View all accounts\n";
        cout << "  2. Close an account\n";
        cout << "  3. Exit admin panel\n";
        printDivider();
        cout << "  Choice: ";

        int ch; cin >> ch;
        switch (ch) {
            case 1: listAllAccounts(accounts); break;
            case 2: deleteAccount(accounts); pauseScreen(); break;
            case 3: return;
            default: printError("Invalid option."); pauseScreen();
        }
    }
}

int main() {
    int nextId = loadNextId();
    vector<Account> accounts = loadAccounts();

    while (true) {
        clearScreen();
        printBanner();
        cout << "  1. Open New Account\n";
        cout << "  2. Login to Account\n";
        cout << "  3. Admin Panel\n";
        cout << "  4. Exit\n";
        printDivider();
        cout << "  Choice: ";

        int ch; cin >> ch;

        switch (ch) {
            case 1:
                createAccount(accounts, nextId);
                break;

            case 2: {
                clearScreen();
                printBanner();
                cout << "  [ Customer Login ]\n";
                printDivider();
                Account* acc = loginAccount(accounts);
                if (!acc) {
                    printError("Login failed. Check your ID and PIN.");
                    pauseScreen();
                } else {
                    accountDashboard(*acc, accounts);
                }
                break;
            }

            case 3:
                clearScreen();
                printBanner();
                adminPanel(accounts);
                break;

            case 4:
                cout << "\n  Thank you for banking with Horizon Bank. Goodbye\n\n";
                return 0;

            default:
                printError("Please choose 1–4.");
                pauseScreen();
        }
    }

    return 0;
}