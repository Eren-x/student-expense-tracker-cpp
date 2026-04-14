#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>
#include <map>
#include <ctime>
#include <limits>

using namespace std;

struct Expense {
    string date;
    string category;
    double amount;
    string description;
};

const string FILE_NAME = "expenses.csv";

const vector<string> CATEGORIES = {
    "Food", "Transport", "Books", "Entertainment",
    "Health", "Clothing", "Utilities", "Other"
};

string getTodayDate() {
    time_t t = time(0);
    struct tm* now = localtime(&t);
    char buf[11];
    strftime(buf, sizeof(buf), "%Y-%m-%d", now);
    return string(buf);
}

void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

void saveToFile(const vector<Expense>& expenses) {
    ofstream file(FILE_NAME);
    if (!file.is_open()) {
        cout << "  [!] Could not open file for saving.\n";
        return;
    }
    file << "date,category,amount,description\n";
    for (const auto& e : expenses) {
        file << e.date << ","
             << e.category << ","
             << fixed << setprecision(2) << e.amount << ","
             << e.description << "\n";
    }
    file.close();
}

vector<Expense> loadFromFile() {
    vector<Expense> expenses;
    ifstream file(FILE_NAME);
    if (!file.is_open()) return expenses;

    string line;
    getline(file, line); // skip header
    while (getline(file, line)) {
        if (line.empty()) continue;
        stringstream ss(line);
        string token;
        Expense e;
        getline(ss, e.date, ',');
        getline(ss, e.category, ',');
        getline(ss, token, ',');
        try { e.amount = stod(token); } catch (...) { continue; }
        getline(ss, e.description);
        expenses.push_back(e);
    }
    file.close();
    return expenses;
}

void printSeparator(char c = '-', int len = 52) {
    cout << "  " << string(len, c) << "\n";
}

void addExpense(vector<Expense>& expenses) {
    Expense e;
    cout << "\n";
    printSeparator();
    cout << "  ADD EXPENSE\n";
    printSeparator();

    // Date
    cout << "  Use today's date? (" << getTodayDate() << ") [y/n]: ";
    char choice;
    cin >> choice;
    clearInput();
    if (tolower(choice) == 'y') {
        e.date = getTodayDate();
    } else {
        cout << "  Enter date (YYYY-MM-DD): ";
        getline(cin, e.date);
    }

    // Category
    cout << "\n  Select category:\n";
    for (int i = 0; i < (int)CATEGORIES.size(); i++) {
        cout << "    " << (i + 1) << ". " << CATEGORIES[i] << "\n";
    }
    cout << "  Choice: ";
    int catChoice;
    cin >> catChoice;
    clearInput();
    if (catChoice < 1 || catChoice > (int)CATEGORIES.size()) {
        e.category = "Other";
    } else {
        e.category = CATEGORIES[catChoice - 1];
    }

    // Amount
    cout << "  Amount (INR): ";
    cin >> e.amount;
    clearInput();

    // Description
    cout << "  Description: ";
    getline(cin, e.description);

    // Sanitize description (remove commas for CSV safety)
    replace(e.description.begin(), e.description.end(), ',', ';');

    expenses.push_back(e);
    saveToFile(expenses);
    cout << "\n  [+] Expense added successfully!\n";
}

void viewAll(const vector<Expense>& expenses) {
    cout << "\n";
    printSeparator('=');
    cout << "  ALL EXPENSES\n";
    printSeparator('=');

    if (expenses.empty()) {
        cout << "  No expenses recorded yet.\n";
        return;
    }

    cout << "  " << left
         << setw(12) << "Date"
         << setw(14) << "Category"
         << setw(10) << "Amount"
         << "Description\n";
    printSeparator();

    double total = 0;
    for (const auto& e : expenses) {
        cout << "  " << left
             << setw(12) << e.date
             << setw(14) << e.category
             << "Rs " << setw(8) << fixed << setprecision(2) << e.amount
             << e.description << "\n";
        total += e.amount;
    }

    printSeparator();
    cout << "  " << setw(36) << "TOTAL SPENT:"
         << "Rs " << fixed << setprecision(2) << total << "\n";
}

void categoryBreakdown(const vector<Expense>& expenses) {
    cout << "\n";
    printSeparator('=');
    cout << "  CATEGORY BREAKDOWN\n";
    printSeparator('=');

    if (expenses.empty()) {
        cout << "  No expenses recorded yet.\n";
        return;
    }

    map<string, double> catTotals;
    double grandTotal = 0;
    for (const auto& e : expenses) {
        catTotals[e.category] += e.amount;
        grandTotal += e.amount;
    }

    cout << "  " << left << setw(16) << "Category"
         << setw(12) << "Amount"
         << setw(8) << "Share"
         << "Bar\n";
    printSeparator();

    for (const auto& pair : catTotals) {
        double pct = (grandTotal > 0) ? (pair.second / grandTotal * 100.0) : 0;
        int bars = (int)(pct / 5);
        cout << "  " << left
             << setw(16) << pair.first
             << "Rs " << setw(9) << fixed << setprecision(2) << pair.second
             << setw(6) << (to_string((int)pct) + "%")
             << string(bars, '#') << "\n";
    }

    printSeparator();
    cout << "  Grand Total: Rs " << fixed << setprecision(2) << grandTotal << "\n";
}

void monthlySummary(const vector<Expense>& expenses) {
    cout << "\n";
    printSeparator('=');
    cout << "  MONTHLY SUMMARY\n";
    printSeparator('=');

    if (expenses.empty()) {
        cout << "  No expenses recorded yet.\n";
        return;
    }

    map<string, double> monthTotals;
    map<string, int> monthCounts;

    for (const auto& e : expenses) {
        string month = (e.date.size() >= 7) ? e.date.substr(0, 7) : "Unknown";
        monthTotals[month] += e.amount;
        monthCounts[month]++;
    }

    cout << "  " << left
         << setw(12) << "Month"
         << setw(8) << "Count"
         << setw(14) << "Total Spent"
         << "Average\n";
    printSeparator();

    for (const auto& pair : monthTotals) {
        double avg = pair.second / monthCounts[pair.first];
        cout << "  " << left
             << setw(12) << pair.first
             << setw(8) << monthCounts[pair.first]
             << "Rs " << setw(11) << fixed << setprecision(2) << pair.second
             << "Rs " << fixed << setprecision(2) << avg << "\n";
    }
}

void exportReport(const vector<Expense>& expenses) {
    cout << "\n  Export as:\n";
    cout << "  1. CSV\n";
    cout << "  2. TXT Report\n";
    cout << "  Choice: ";
    int choice;
    cin >> choice;
    clearInput();

    if (choice == 1) {
        // Already saved as CSV — just confirm
        cout << "  [+] Data is already saved in '" << FILE_NAME << "'\n";
        cout << "  You can open it directly in Excel or Google Sheets.\n";
    } else if (choice == 2) {
        string reportFile = "expense_report.txt";
        ofstream out(reportFile);
        if (!out.is_open()) {
            cout << "  [!] Could not create report file.\n";
            return;
        }

        double grandTotal = 0;
        map<string, double> catTotals;
        map<string, double> monthTotals;

        for (const auto& e : expenses) {
            grandTotal += e.amount;
            catTotals[e.category] += e.amount;
            string month = (e.date.size() >= 7) ? e.date.substr(0, 7) : "Unknown";
            monthTotals[month] += e.amount;
        }

        out << "================================================\n";
        out << "           STUDENT EXPENSE REPORT\n";
        out << "================================================\n\n";

        out << "ALL EXPENSES:\n";
        out << string(50, '-') << "\n";
        out << left << setw(12) << "Date" << setw(14) << "Category"
            << setw(10) << "Amount" << "Description\n";
        out << string(50, '-') << "\n";
        for (const auto& e : expenses) {
            out << left << setw(12) << e.date << setw(14) << e.category
                << "Rs " << setw(8) << fixed << setprecision(2) << e.amount
                << e.description << "\n";
        }
        out << "\nTOTAL SPENT: Rs " << fixed << setprecision(2) << grandTotal << "\n\n";

        out << "CATEGORY BREAKDOWN:\n";
        out << string(50, '-') << "\n";
        for (const auto& pair : catTotals) {
            double pct = (grandTotal > 0) ? (pair.second / grandTotal * 100.0) : 0;
            out << left << setw(16) << pair.first
                << "Rs " << setw(10) << fixed << setprecision(2) << pair.second
                << "(" << (int)pct << "%)\n";
        }

        out << "\nMONTHLY SUMMARY:\n";
        out << string(50, '-') << "\n";
        for (const auto& pair : monthTotals) {
            out << left << setw(12) << pair.first
                << "Rs " << fixed << setprecision(2) << pair.second << "\n";
        }

        out << "\n================================================\n";
        out.close();
        cout << "  [+] Report saved to '" << reportFile << "'\n";
    } else {
        cout << "  [!] Invalid choice.\n";
    }
}

void deleteExpense(vector<Expense>& expenses) {
    if (expenses.empty()) {
        cout << "  No expenses to delete.\n";
        return;
    }

    viewAll(expenses);
    cout << "\n  Enter expense number to delete (1-" << expenses.size() << "): ";
    int idx;
    cin >> idx;
    clearInput();

    if (idx < 1 || idx > (int)expenses.size()) {
        cout << "  [!] Invalid number.\n";
        return;
    }

    expenses.erase(expenses.begin() + idx - 1);
    saveToFile(expenses);
    cout << "  [+] Expense deleted.\n";
}

void showMenu() {
    cout << "\n";
    printSeparator('=');
    cout << "  STUDENT EXPENSE TRACKER\n";
    printSeparator('=');
    cout << "  1. Add expense\n";
    cout << "  2. View all expenses\n";
    cout << "  3. Category breakdown\n";
    cout << "  4. Monthly summary\n";
    cout << "  5. Export report\n";
    cout << "  6. Delete an expense\n";
    cout << "  7. Exit\n";
    printSeparator();
    cout << "  Choice: ";
}

int main() {
    vector<Expense> expenses = loadFromFile();
    cout << "\n  Loaded " << expenses.size() << " expense(s) from file.\n";

    int choice;
    while (true) {
        showMenu();
        if (!(cin >> choice)) {
            clearInput();
            continue;
        }
        clearInput();

        switch (choice) {
            case 1: addExpense(expenses); break;
            case 2: viewAll(expenses); break;
            case 3: categoryBreakdown(expenses); break;
            case 4: monthlySummary(expenses); break;
            case 5: exportReport(expenses); break;
            case 6: deleteExpense(expenses); break;
            case 7:
                cout << "\n  Goodbye! Stay on budget.\n\n";
                return 0;
            default:
                cout << "  [!] Invalid choice. Try again.\n";
        }
    }
}
