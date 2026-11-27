# 🏥 Pharmacy Management System (C++)

A console-based Pharmacy Management System developed in **C++** using procedural programming concepts as a **1st Semester Programming Fundamentals (PF)** project.

---

## 📌 Features

- **Role-Based Access Control**:
  - **Admin**: Full control over inventory (Add, View, Update, Delete medicines) and staff management (Add, View, Delete employees).
  - **Employee**: Can view medicines, search stock, add medicine, and perform sales (billing).
- **Inventory Management**:
  - Track medicine name, price, quantity, and expiry date.
  - Automatic quantity deduction upon sale.
- **Input Validation**:
  - Custom numeric and integer validation to avoid standard stream lockups.
  - Strict expiry date format validation (`MM/YYYY`).
- **Data Persistence**:
  - Automatic saving and loading using flat text files (`medicines.txt` and `users.txt`).
- **Interactive Terminal UI**:
  - ANSI colored output for status updates, menus, and error messages.

---

## 👥 Default Login Credentials

Upon first run (or using the included data files), the following accounts are pre-configured:

| Role | User ID | Password | Access Level |
| :--- | :--- | :--- | :--- |
| **Admin** | `1001` | `123` | Full Administrative Privileges |
| **Employee** | `1002` | `345` | Sales & Inventory Operations |

---

## 🛠️ How to Compile and Run

### Prerequisites
- GCC / MinGW (`g++`) or any standard C++ compiler.
- Windows OS (uses Windows console commands like `cls` and `color`).

### Compilation
Open your terminal in the project directory and run:

```bash
g++ -o pharmacy_system pharmacy_management_340.cpp
```

### Execution
Run the compiled executable:

```bash
./pharmacy_system.exe
```

---

## 📂 Project Structure

```text
├── pharmacy_management_340.cpp   # Main C++ source code
├── medicines.txt                 # Data store for medicine inventory
├── users.txt                     # Data store for registered users
├── .gitignore                    # Excludes build binaries (.exe) and IDE settings
└── README.md                     # Project documentation
```

---

## 🎓 Academic Context
- **Course**: Programming Fundamentals (PF) - 1st Semester
- **Language**: C++
- **Techniques Used**: Parallel arrays, functions, pass-by-value, file I/O (`fstream`), string manipulation, and console UI styling.
