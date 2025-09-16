#include <iostream>
#include <iomanip>
#include <string>
#include <list>
#include <unordered_map>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <vector>

using namespace std;

// ====================== Transaction Class ======================
class Transaction {
private:
    string date, time, category, description, type, nature;
    float amount;

public:
    Transaction() : amount(0.0) {}
    Transaction(string d, string t, string c, string desc, float a, string tp, string n) {
        date = d; time = t; category = c; description = desc;
        amount = a; type = tp; nature = n;
    }

    // Getters
    string getDate() const { return date; }
    string getTime() const { return time; }
    string getCategory() const { return category; }
    string getDescription() const { return description; }
    float getAmount() const { return amount; }
    string getType() const { return type; }
    string getNature() const { return nature; }

    // Display
    void display() const {
        cout << left << setw(12) << date
             << setw(8) << time
             << setw(12) << type
             << setw(12) << nature
             << setw(15) << category
             << setw(25) << description
             << "$" << fixed << setprecision(2) << amount << endl;
    }

    // Save transaction as CSV line (PLAIN TEXT)
    string serialize() const {
        return date + "," + time + "," + type + "," + nature + "," +
               category + "," + description + "," + to_string(amount);
    }

    // Load transaction from CSV line
    static Transaction deserialize(const string &line) {
        stringstream ss(line);
        string d, t, tp, n, c, desc, amtStr;
        getline(ss, d, ',');
        getline(ss, t, ',');
        getline(ss, tp, ',');
        getline(ss, n, ',');
        getline(ss, c, ',');
        getline(ss, desc, ',');
        getline(ss, amtStr, ',');
        float a = stof(amtStr);
        return Transaction(d, t, c, desc, a, tp, n);
    }
};

// ====================== Global Data ======================
list<Transaction> transactions;
unordered_map<string, string> users;   // username -> hashed password
unordered_map<string, string> roles;   // username -> role ("admin" / "user")

// ====================== Password Hashing ======================
string simpleHash(const string &password) {
    unsigned long hash = 5381;
    for (char c : password) {
        hash = ((hash << 5) + hash) + c;
    }
    return to_string(hash);
}

// ====================== File Handling ======================
void loadTransactions() {
    ifstream file("transactions.txt");
    string line;
    while (getline(file, line)) {
        if (!line.empty()) {
            transactions.push_back(Transaction::deserialize(line));
        }
    }
    file.close();
}

void saveTransactions() {
    ofstream file("transactions.txt");
    for (const auto &t : transactions) {
        file << t.serialize() << endl;
    }
    file.close();
}

void loadUsers() {
    ifstream file("users.txt");
    string line;
    while (getline(file, line)) {
        stringstream ss(line);
        string username, passwordHash, role;
        getline(ss, username, ',');
        getline(ss, passwordHash, ',');
        getline(ss, role, ',');
        users[username] = passwordHash;
        roles[username] = role;
    }
    file.close();
}

void saveUsers() {
    ofstream file("users.txt");
    for (auto &u : users) {
        file << u.first << "," << u.second << "," << roles[u.first] << endl;
    }
    file.close();
}

// ====================== User Authentication ======================
string login() {
    string username, password;
    cout << "Username: "; cin >> username;
    cout << "Password: "; cin >> password;

    if (users.find(username) != users.end() &&
        users[username] == simpleHash(password)) {
        cout << "Login successful. Role: " << roles[username] << endl;
        return roles[username];
    }
    cout << "Invalid username or password.\n";
    return "";
}

void registerUser() {
    string username, password, role;
    cout << "Choose a username: "; cin >> username;
    if (users.find(username) != users.end()) {
        cout << "Username already exists.\n";
        return;
    }
    cout << "Choose a password: "; cin >> password;
    cout << "Role (admin/user): "; cin >> role;
    users[username] = simpleHash(password);
    roles[username] = role;
    saveUsers();
    cout << "User registered successfully!\n";
}

// ====================== Core Functions ======================
void addTransaction() {
    string date, time, category, description, type, nature;
    float amount;

    cout << "Enter date (DD/MM/YYYY): "; cin >> date;
    cout << "Enter time (HH:MM): "; cin >> time;

    int choiceType;
    cout << "Type: 1. Income  2. Expense: ";
    while (!(cin >> choiceType) || (choiceType != 1 && choiceType != 2)) {
        cin.clear(); cin.ignore(10000, '\n');
        cout << "Invalid choice! Enter 1 or 2: ";
    }
    type = (choiceType == 1) ? "Income" : "Expense";

    int choiceNature;
    cout << "Nature: 1. Fixed  2. Variable: ";
    while (!(cin >> choiceNature) || (choiceNature != 1 && choiceNature != 2)) {
        cin.clear(); cin.ignore(10000, '\n');
        cout << "Invalid choice! Enter 1 or 2: ";
    }
    nature = (choiceNature == 1) ? "Fixed" : "Variable";

    cout << "Enter category: "; cin >> category;
    cin.ignore();
    cout << "Enter description: "; getline(cin, description);

    cout << "Enter amount: ";
    while (!(cin >> amount)) {
        cin.clear(); cin.ignore(10000, '\n');
        cout << "Invalid amount. Enter again: ";
    }

    transactions.push_back(Transaction(date, time, category, description, amount, type, nature));
    cout << "Transaction added successfully!\n";
}

void deleteTransaction(string role) {
    if (role != "admin") {
        cout << "Only admins can delete transactions!\n";
        return;
    }
    if (transactions.empty()) {
        cout << "No transactions to delete.\n"; return;
    }

    int index = 0;
    for (auto &t : transactions) {
        cout << ++index << ". "; t.display();
    }

    int choice;
    cout << "Enter transaction number to delete: ";
    cin >> choice;

    if (choice < 1 || choice > index) {
        cout << "Invalid choice.\n"; return;
    }

    auto it = transactions.begin();
    advance(it, choice - 1);
    transactions.erase(it);
    cout << "Transaction deleted.\n";
}

void displayTransactions() {
    if (transactions.empty()) {
        cout << "No transactions recorded.\n"; return;
    }

    cout << "\n==== Transaction List ====\n";
    cout << left << setw(12) << "Date"
         << setw(8) << "Time"
         << setw(12) << "Type"
         << setw(12) << "Nature"
         << setw(15) << "Category"
         << setw(25) << "Description"
         << "Amount\n";
    cout << string(90, '-') << endl;

    for (const auto &t : transactions) {
        t.display();
    }
}

void searchTransaction() {
    if (transactions.empty()) {
        cout << "No transactions available.\n"; return;
    }

    int option;
    cout << "Search by: 1. Date  2. Category\nEnter option: ";
    cin >> option;

    string keyword;
    cout << "Enter keyword: "; cin >> keyword;

    bool found = false;
    for (const auto &t : transactions) {
        if ((option == 1 && t.getDate() == keyword) ||
            (option == 2 && t.getCategory() == keyword)) {
            t.display(); found = true;
        }
    }
    if (!found) cout << "No transactions found.\n";
}

void sortTransactions() {
    if (transactions.size() < 2) {
        cout << "Not enough transactions to sort.\n"; return;
    }

    int choice;
    cout << "Sort by: 1. Time  2. Category  3. Amount\nEnter choice: ";
    cin >> choice;

    vector<Transaction> vec(transactions.begin(), transactions.end());

    if (choice == 1) {
        sort(vec.begin(), vec.end(), [](const Transaction &a, const Transaction &b) {
            return a.getTime() < b.getTime();
        });
    } else if (choice == 2) {
        sort(vec.begin(), vec.end(), [](const Transaction &a, const Transaction &b) {
            return a.getCategory() < b.getCategory();
        });
    } else if (choice == 3) {
        sort(vec.begin(), vec.end(), [](const Transaction &a, const Transaction &b) {
            return a.getAmount() < b.getAmount();
        });
    } else {
        cout << "Invalid choice.\n"; return;
    }

    cout << "\n==== Sorted Transactions ====\n";
    for (auto &t : vec) t.display();
}

// ====================== Menu ======================
int main() {
    loadUsers();
    loadTransactions();

    cout << "==== Welcome to Personal Finance Tracker ====\n";

    int opt;
    cout << "1. Login\n2. Register\nChoose option: ";
    cin >> opt;

    string role;
    if (opt == 1) {
        role = login();
        if (role.empty()) return 0;
    } else if (opt == 2) {
        registerUser();
        role = login();
        if (role.empty()) return 0;
    } else {
        cout << "Invalid option.\n"; return 0;
    }

    int choice;
    do {
        cout << "\n===== Menu =====\n";
        cout << "1. Add Transaction\n";
        cout << "2. Delete Transaction\n";
        cout << "3. Display All Transactions\n";
        cout << "4. Search Transaction\n";
        cout << "5. Sort Transactions\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: addTransaction(); break;
            case 2: deleteTransaction(role); break;
            case 3: displayTransactions(); break;
            case 4: searchTransaction(); break;
            case 5: sortTransactions(); break;
            case 6:
                saveTransactions();
                cout << "Goodbye!\n";
                break;
            default: cout << "Invalid choice.\n"; break;
        }
    } while (choice != 6);

    return 0;
}
