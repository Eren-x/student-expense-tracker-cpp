# 💸 Student Expense Tracker (C++ CLI)

A lightweight and efficient **command-line expense tracking system** built in C++.  
Designed to help students monitor daily spending, analyze habits, and stay within budget.

---

## ✨ Highlights

- 📌 Simple and intuitive CLI interface  
- 📁 Persistent storage using CSV files  
- 📊 Built-in analytics (category + monthly insights)  
- ⚡ Fast, lightweight, and dependency-free  

---

## 🧠 Features

### ➕ Expense Management
- Add expenses with:
  - Date (custom or auto)
  - Category (Food, Transport, etc.)
  - Amount (INR)
  - Description

### 📄 Data Visualization (CLI)
- View all expenses in a structured table  
- Total spending calculation  

### 📊 Insights & Analytics
- Category-wise breakdown with percentage distribution  
- Monthly summaries with:
  - Total spending  
  - Number of transactions  
  - Average expense  

### 📤 Export Options
- CSV file (for Excel / Google Sheets)
- Detailed TXT report with:
  - Full expense log  
  - Category analysis  
  - Monthly summary  

### ❌ Data Control
- Delete specific expense entries  

---

## 🛠️ Tech Stack

- **Language:** C++  
- **Concepts Used:**
  - File Handling (CSV)
  - STL (vector, map, stringstream)
  - Structured data (structs)
  - Menu-driven program design  

---

## 📂 File Structure

project/
│── main.cpp  
│── expenses.csv          # Auto-generated  
│── expense_report.txt    # Generated on export  

---

## ⚙️ Setup & Execution

### 1. Clone the repository
git clone https://github.com/your-username/student-expense-tracker-cpp.git  
cd student-expense-tracker-cpp  

### 2. Compile
g++ main.cpp -o tracker  

### 3. Run
./tracker  

---

## 🖥️ Sample Workflow

1. Add expense  
2. View all expenses  
3. Category breakdown  
4. Monthly summary  
5. Export report  
6. Delete an expense  
7. Exit  

---

## 📈 What This Project Demonstrates

- Real-world use of **file persistence in C++**  
- Data aggregation using **maps and vectors**  
- Clean formatting using **iomanip**  
- Building a complete **menu-driven CLI application**  

---

## 🚀 Possible Improvements

- 🔍 Search & filter functionality  
- 📊 Graphical charts (using external libs)  
- 💰 Budget limit + alerts  
- 🌐 Web or GUI version  

---

## 🤝 Contribution

Contributions are welcome!  
Feel free to fork, improve, and submit a pull request.

---

## 👨‍💻 Author

Built as a learning project to strengthen C++ fundamentals and problem-solving skills.
