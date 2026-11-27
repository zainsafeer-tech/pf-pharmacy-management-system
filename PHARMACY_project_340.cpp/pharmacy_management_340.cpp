#include <iostream>
#include <string>
#include <windows.h>
#include <fstream>  
using namespace std;

//  COLORS 
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define MAGENTA "\033[35m"
#define CYAN    "\033[36m"
#define RESET   "\033[0m"

//  PROTOTYPES 
bool isNumber(string s);
bool isInteger(string s);
int findMed(string name);
int findUser(int id, string pass);
bool addMed(string name, float price, int qty, string exp);
bool updateMed(string oldName, string newName, float price, int qty, string exp);
bool deleteMed(string name);
bool addEmp(string name, string pass, string role);
bool deleteEmp(int id);
bool sellMedicine(string name, int qty);
int searchMed(string name);
void loadUserData();
void saveUserData();
void loadMedData();
void saveMedData();
bool isValidExpiry(string exp);
int getNextUserID();
void clearScreen();

// GLOBAL DATA 
int userID[20];
string userName[20];
string userPass[20];
string userRole[20];
int userCount = 0;

string medName[50];
float medPrice[50];
int medQty[50];
string medExpiry[50];
int medCount = 0;




// MAIN 
int main() {
    loadUserData();
    loadMedData();
    
    system("color 0C"); 

cout << "\n";
cout << "                +++++\n";
cout << "                +++++\n";
cout << "        +++++++++++++++++++++\n";
cout << "        +   PHARMACY SYSTEM  +\n";
cout << "        +++++++++++++++++++++\n";
cout << "                +++++\n";
cout << "                +++++\n\n";

    while (true) {
        cout << "\n" << GREEN << "1. Sign Up" << RESET << endl;
        cout << GREEN << "2. Sign In" << RESET << endl;
        cout << GREEN << "3. Exit" << RESET << endl;
        cout << YELLOW << "Choose: " << RESET;
        
        string choiceStr;
        getline(cin, choiceStr);
        
        if (choiceStr == "1") {
            clearScreen();
            string name, pass, role;
            cout << "Name: ";
            getline(cin, name);
            cout << "Password: ";
            getline(cin, pass);
            cout << "Role (admin/employee): ";
            getline(cin, role);

            
            for (int i = 0; i < role.length(); i++) {
                if (role[i] >= 'A' && role[i] <= 'Z') role[i] = role[i] + 32;
            }

            if (role != "admin" && role != "employee") {
                cout << RED << "Role must be 'admin' or 'employee'.\n" << RESET;
                continue;
            }

            if (addEmp(name, pass, role)) {
                saveUserData();
                cout << GREEN << name << " added! ID: " << userID[userCount-1] << "\n" << RESET;
            } else {
                cout << RED << "Max users reached.\n" << RESET;
            }
        }

        else if (choiceStr == "2") {
            clearScreen();
            string idStr, pass;
            cout << "ID: ";
            getline(cin, idStr);
            cout << "Pass: ";
            getline(cin, pass);

            if (!isInteger(idStr)) { 
                cout << RED << "ID must be an integer.\n" << RESET;
                continue;
            }

            int id = stoi(idStr);

            int idx = findUser(id, pass);
            if (idx == -1) {
                cout << RED << "Wrong ID/Pass!\n" << RESET;
            } else {
                cout << GREEN << "Welcome, " << userName[idx] << "!\n" << RESET;

                if (userRole[idx] == "admin") {
                    clearScreen();
                    while (true) {
                        cout << "\n" << BLUE << "--- ADMIN MENU ---" << RESET << endl;
                        cout << GREEN << "1. Add Medicine" << RESET << endl;
                        cout << GREEN << "2. View Medicines" << RESET << endl;
                        cout << GREEN << "3. Update Medicine" << RESET << endl;
                        cout << GREEN << "4. Delete Medicine" << RESET << endl;
                        cout << GREEN << "5. Add Employee" << RESET << endl;
                        cout << GREEN << "6. View Employees" << RESET << endl;
                        cout << GREEN << "7. Delete Employee" << RESET << endl;
                        cout << GREEN << "8. Back" << RESET << endl;
                        cout << YELLOW << "Choose: " << RESET;
                        
                        string optStr;
                        getline(cin, optStr);
                        
                        if (optStr == "1") {
                            clearScreen();
                            string n, e;
                            string pStr, qStr;
                            cout << "Name: "; getline(cin, n);
                            cout << "Price: "; getline(cin, pStr);
                            cout << "Qty: "; getline(cin, qStr);
                            cout << "Expiry (MM/YYYY): "; getline(cin, e);

                            if (!isNumber(pStr)) {
                                cout << RED << "Price must be a number.\n" << RESET;
                                continue;
                            }
                            
                            if (!isInteger(qStr)) {
                                cout << RED << "Qty must be an integer.\n" << RESET;
                                continue;
                            }

                            if (!isValidExpiry(e)) {
                                cout << RED << "Expiry must be in MM/YYYY format (e.g., 12/2026) and valid.\n" << RESET;
                                continue;
                            }

                            float p = stof(pStr);
                            int q = stoi(qStr);

                            if (addMed(n, p, q, e)) {
                                saveMedData();
                                cout << GREEN << "Added.\n" << RESET;
                            } else 
                                cout << RED << "Failed.\n" << RESET;
                        }

                        else if (optStr == "2") {
                            clearScreen();
                            if (medCount == 0) 
                                cout << RED << "No medicines.\n" << RESET;
                            else {
                                cout << "\n" << CYAN << "Medicines:" << RESET << endl;
                                for (int i = 0; i < medCount; i++) {
                                    cout << (i+1) << ". " << medName[i];
                                    cout << " (" << medQty[i] << " @ Rs." << medPrice[i] << ")\n";
                                }
                            }
                        }

                        else if (optStr == "3") {
                            clearScreen();
                            string oldN, newN, exp;
                            string pStr, qStr;
                            cout << "Update which? "; getline(cin, oldN);
                            int i = findMed(oldN);
                            if (i == -1) { 
                                cout << RED << "Not found.\n" << RESET; 
                                continue; 
                            }
                            cout << "New name: "; getline(cin, newN);
                            cout << "New price: "; getline(cin, pStr);
                            cout << "New qty: "; getline(cin, qStr);
                            cout << "New expiry (MM/YYYY): "; getline(cin, exp);

                            if (!isNumber(pStr)) {
                                cout << RED << "Price must be a number.\n" << RESET;
                                continue;
                            }
                            
                            if (!isInteger(qStr)) {
                                cout << RED << "Qty must be an integer.\n" << RESET;
                                continue;
                            }

                            if (!isValidExpiry(exp)) {
                                cout << RED << "Expiry must be in MM/YYYY format (e.g., 12/2026) and valid.\n" << RESET;
                                continue;
                            }

                            float p = stof(pStr);
                            int q = stoi(qStr);

                            if (updateMed(oldN, newN, p, q, exp)) {
                                saveMedData();
                                cout << GREEN << "Updated.\n" << RESET;
                            } else
                                cout << RED << "Failed.\n" << RESET;
                        }

                        else if (optStr == "4") {
                            clearScreen();
                            string n;
                            cout << "Delete which? "; getline(cin, n);
                            if (deleteMed(n)) {
                                saveMedData();
                                cout << GREEN << "Deleted.\n" << RESET;
                            } else 
                                cout << RED << "Not found.\n" << RESET;
                        }

                        else if (optStr == "5") {
                            clearScreen();
                            string name, pass, role;
                            cout << "Name: "; getline(cin, name);
                            cout << "Pass: "; getline(cin, pass);
                            cout << "Role: "; getline(cin, role);
                            // Convert role to lowercase
                            for (int i = 0; i < role.length(); i++) {
                                if (role[i] >= 'A' && role[i] <= 'Z') role[i] = role[i] + 32;
                            }
                            if (role != "admin" && role != "employee") {
                                cout << RED << "Invalid role.\n" << RESET;
                                continue;
                            }
                            if (addEmp(name, pass, role)) {
                                saveUserData();
                                cout << GREEN << name << " added. ID: " << userID[userCount-1] << "\n" << RESET;
                            } else
                                cout << RED << "Full.\n" << RESET;
                        }

                        else if (optStr == "6") {
                            clearScreen();
                            cout << "\n" << CYAN << "Employees:" << RESET << endl;
                            for (int i = 0; i < userCount; i++) {
                                if (userRole[i] == "employee") {
                                    cout << "ID: " << userID[i] << " | " << userName[i] << "\n";
                                }
                            }
                        }

                        else if (optStr == "7") {
                            clearScreen();
                            string idStr;
                            cout << "Employee ID to delete: "; getline(cin, idStr);
                            if (!isInteger(idStr)) {
                                cout << RED << "ID must be integer.\n" << RESET;
                                continue;
                            }
                            int id = stoi(idStr);
                            if (deleteEmp(id)) {
                                saveUserData();
                                cout << GREEN << "Employee deleted.\n" << RESET;
                            } else
                                cout << RED << "Not found or is admin.\n" << RESET;
                        }

                        else if (optStr == "8") {
                            break;
                        }

                        else {
                            cout << RED << "Invalid option.\n" << RESET;
                        }
                    }
                } 
                
                else {
                    clearScreen();
                    while (true) {
                        cout << "\n" << BLUE << "--- EMPLOYEE MENU ---" << RESET << endl;
                        cout << GREEN << "1. Add Medicine" << RESET << endl;
                        cout << GREEN << "2. View Medicines" << RESET << endl;
                        cout << GREEN << "3. Search Medicine" << RESET << endl;
                        cout << GREEN << "4. Sell Medicine" << RESET << endl;
                        cout << GREEN << "5. Logout" << RESET << endl;
                        cout << YELLOW << "Choose: " << RESET;
                        
                        string optStr;
                        getline(cin, optStr);
                        
                        if (optStr == "1") {
                            clearScreen();
                            string n, e;
                            string pStr, qStr;
                            cout << "Name: "; getline(cin, n);
                            cout << "Price: "; getline(cin, pStr);
                            cout << "Qty: "; getline(cin, qStr);
                            cout << "Expiry (MM/YYYY): "; getline(cin, e);

                            if (!isNumber(pStr)) {
                                cout << RED << "Price must be a number.\n" << RESET;
                                continue;
                            }
                            
                            if (!isInteger(qStr)) {
                                cout << RED << "Qty must be an integer.\n" << RESET;
                                continue;
                            }

                            if (!isValidExpiry(e)) {
                                cout << RED << "Expiry must be in MM/YYYY format (e.g., 12/2026) and valid.\n" << RESET;
                                continue;
                            }

                            float p = stof(pStr);
                            int q = stoi(qStr);

                            if (addMed(n, p, q, e)) {
                                saveMedData();
                                cout << GREEN << "Added.\n" << RESET;
                            } else 
                                cout << RED << "Failed.\n" << RESET;
                        }

                        else if (optStr == "2") {
                            clearScreen();
                            if (medCount == 0) 
                                cout << RED << "No medicines.\n" << RESET;
                            else {
                                cout << "\n" << CYAN << "Medicines:" << RESET << endl;
                                for (int i = 0; i < medCount; i++) {
                                    cout << (i+1) << ". " << medName[i];
                                    cout << " (" << medQty[i] << " @ Rs." << medPrice[i] << ")\n";
                                }
                            }
                        }

                        else if (optStr == "3") {
                            clearScreen();
                            string n;
                            cout << "Search medicine: "; getline(cin, n);
                            // Convert to lowercase for case-insensitive search
                            string lowerN = n;
                            for (int i = 0; i < lowerN.length(); i++) {
                                if (lowerN[i] >= 'A' && lowerN[i] <= 'Z') lowerN[i] = lowerN[i] + 32;
                            }
                            
                            int idx = -1;
                            for (int i = 0; i < medCount; i++) {
                                string lowerMedName = medName[i];
                                for (int j = 0; j < lowerMedName.length(); j++) {
                                    if (lowerMedName[j] >= 'A' && lowerMedName[j] <= 'Z') lowerMedName[j] = lowerMedName[j] + 32;
                                }
                                if (lowerMedName == lowerN) {
                                    idx = i;
                                    break;
                                }
                            }
                            
                            if (idx != -1) {
                                cout << GREEN << "Found: " << medName[idx];
                                cout << ", Qty: " << medQty[idx];
                                cout << ", Rs." << medPrice[idx] << "\n" << RESET;
                            } else {
                                cout << RED << "Not found.\n" << RESET;
                            }
                        }

                        else if (optStr == "4") {
                            clearScreen();
                            string n;
                            string qStr;
                            cout << "Medicine to sell: "; getline(cin, n);
                            cout << "Quantity: "; getline(cin, qStr);

                            if (!isInteger(qStr)) {
                                cout << RED << "Quantity must be integer.\n" << RESET;
                                continue;
                            }

                            int q = stoi(qStr);

                            if (sellMedicine(n, q)) {
                                saveMedData();
                                cout << GREEN << "Sold " << q << " of " << n << ".\n" << RESET;
                            } else {
                                cout << RED << "Not enough stock or not found.\n" << RESET;
                            }
                        }

                        else if (optStr == "5") {
                            cout << YELLOW << "Logging out.\n" << RESET;
                            break;
                        }

                        else {
                            cout << RED << "Invalid option.\n" << RESET;
                        }
                    }
                }
            }
        }

        else if (choiceStr == "3") {
            saveUserData();
            saveMedData();
            cout << "\n" << GREEN << "Allah Hafiz.\n" << RESET;
            break;
        }

        else {
            cout << RED << "Invalid choice.\n" << RESET;
        }
    }
    return 0;
}

// ===== FUNCTIONS =====
int getNextUserID() {
    int maxID = 0;
    for (int i = 0; i < userCount; i++) {
        if (userID[i] > maxID) maxID = userID[i];
    }
    return maxID + 1;
}


bool isValidExpiry(string exp) {
    if (exp.length() != 7 || exp[2] != '/') return false; 
    
    string month = exp.substr(0, 2);
    string year = exp.substr(3, 4);
    
    if (!isInteger(month) || !isInteger(year)) return false;
    
    int m = stoi(month);
    int y = stoi(year);
    
    if (m < 1 || m > 12) return false;
    if (y < 2024) return false; 
    
    return true;
}


bool isInteger(string s) {
    if (s.length() == 0) return false;
    for (int i = 0; i < s.length(); i++) {
        if (s[i] < '0' || s[i] > '9') return false;
    }
    return true;
}

// ===== IS NUMBER FUNCTION (FOR DECIMALS) =====
bool isNumber(string s) {
    if (s.length() == 0) return false;
    int decimalCount = 0;
    for (int i = 0; i < s.length(); i++) {
        if (s[i] >= '0' && s[i] <= '9') continue;
        if (s[i] == '.' && decimalCount == 0) {
            decimalCount++;
            continue;
        }
        return false;
    }
    return true;
}

// LOAD/SAVE FUNCTIONS 
void loadUserData() {
    ifstream file("users.txt");
    userCount = 0;
    if (file.is_open()) {
        while (file >> userID[userCount] >> userName[userCount] >> userPass[userCount] >> userRole[userCount]) {
            if (userCount < 19) userCount++; 
        }
        file.close();
    } else {
       
        userID[0] = 1001; userName[0] = "zain"; userPass[0] = "123"; userRole[0] = "admin";
        userID[1] = 1002; userName[1] = "ali"; userPass[1] = "345"; userRole[1] = "employee";
        userCount = 2;
        saveUserData();
    }
}

void saveUserData() {
    ofstream file("users.txt");
    if (file.is_open()) {
        for (int i = 0; i < userCount; i++) {
            file << userID[i] << " " << userName[i] << " " << userPass[i] << " " << userRole[i] << endl;
        }
        file.close();
    }
}

void loadMedData() {
    ifstream file("medicines.txt");
    medCount = 0;
    if (file.is_open()) {
        while (file >> medName[medCount] >> medPrice[medCount] >> medQty[medCount] >> medExpiry[medCount]) {
            if (medCount < 49) medCount++;
        }
        file.close();
    } else {
        
        medName[0] = "Paracetamol"; medPrice[0] = 20.0; medQty[0] = 100; medExpiry[0] = "12/2026";
        medName[1] = "Amoxil"; medPrice[1] = 55.5; medQty[1] = 80; medExpiry[1] = "08/2025";
        medCount = 2;
        saveMedData();
    }
}

void saveMedData() {
    ofstream file("medicines.txt");
    if (file.is_open()) {
        for (int i = 0; i < medCount; i++) {
            file << medName[i] << " " << medPrice[i] << " " << medQty[i] << " " << medExpiry[i] << endl;
        }
        file.close();
    }
}

//  CLEAR SCREEN FUNCTION 
void clearScreen() {
    system("cls");
}

int findMed(string name) {
    
    string lowerName = name;
    for (int i = 0; i < lowerName.length(); i++) {
        if (lowerName[i] >= 'A' && lowerName[i] <= 'Z') lowerName[i] = lowerName[i] + 32;
    }
    
    for (int i = 0; i < medCount && i < 50; i++) {
        string lowerMedName = medName[i];
        for (int j = 0; j < lowerMedName.length(); j++) {
            if (lowerMedName[j] >= 'A' && lowerMedName[j] <= 'Z') lowerMedName[j] = lowerMedName[j] + 32;
        }
        if (lowerMedName == lowerName) return i;
    }
    return -1;
}

int findUser(int id, string pass) {
    for (int i = 0; i < userCount && i < 20; i++) {
        if (userID[i] == id && userPass[i] == pass) return i;
    }
    return -1;
}

bool addMed(string name, float price, int qty, string exp) {
    if (medCount >= 50) return false;
    if (findMed(name) != -1) return false;
    medName[medCount] = name;
    medPrice[medCount] = price;
    medQty[medCount] = qty;
    medExpiry[medCount] = exp;
    medCount++;
    return true;
}

bool updateMed(string oldName, string newName, float price, int qty, string exp) {
    int i = findMed(oldName);
    if (i == -1) return false;
    medName[i] = newName;
    medPrice[i] = price;
    medQty[i] = qty;
    medExpiry[i] = exp;
    return true;
}

bool deleteMed(string name) {
    int i = findMed(name);
    if (i == -1) return false;
    for (int j = i; j < medCount-1 && j < 49; j++) {
        medName[j] = medName[j+1];
        medPrice[j] = medPrice[j+1];
        medQty[j] = medQty[j+1];
        medExpiry[j] = medExpiry[j+1];
    }
    medCount--;
    return true;
}

bool addEmp(string name, string pass, string role) {
    if (userCount >= 20) return false;
    userID[userCount] = getNextUserID(); // Use dynamic ID generation
    userName[userCount] = name;
    userPass[userCount] = pass;
    userRole[userCount] = role;
    userCount++;
    return true;
}

bool deleteEmp(int id) {
    int i = -1;
    for (int j = 0; j < userCount && j < 20; j++) {
        if (userID[j] == id && userRole[j] == "employee") {
            i = j;
            break;
        }
    }
    if (i == -1) return false;
    for (int j = i; j < userCount-1 && j < 19; j++) {
        userID[j] = userID[j+1];
        userName[j] = userName[j+1];
        userPass[j] = userPass[j+1];
        userRole[j] = userRole[j+1];
    }
    userCount--;
    return true;
}

bool sellMedicine(string name, int qty) {
    int i = findMed(name);
    if (i == -1) return false;
    if (medQty[i] < qty) return false;
    medQty[i] = medQty[i] - qty;
    return true;
}

int searchMed(string name) {
    string lowerName = name;
    for (int i = 0; i < lowerName.length(); i++) {
        if (lowerName[i] >= 'A' && lowerName[i] <= 'Z') lowerName[i] = lowerName[i] + 32;
    }
    
    for (int i = 0; i < medCount && i < 50; i++) {
        string lowerMedName = medName[i];
        for (int j = 0; j < lowerMedName.length(); j++) {
            if (lowerMedName[j] >= 'A' && lowerMedName[j] <= 'Z') lowerMedName[j] = lowerMedName[j] + 32;
        }
        if (lowerMedName == lowerName) return i;
    }
    return -1;
}