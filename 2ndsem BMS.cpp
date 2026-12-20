#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <string>
#include <conio.h>  // For _getch() to hide password
using namespace std;

class Person {
protected:
    string name;
    string phone;
    string address;
    
public:
    virtual void showDetails() = 0;
    virtual ~Person() {}
    
    void setName(string n) { name = n; }
    void setPhone(string p) { phone = p; }
    void setAddress(string a) { address = a; }
    
    string getName() { return name; }
    string getPhone() { return phone; }
    string getAddress() { return address; }
};

class BankAccount {
private:
    string accountNumber;
    string password;
    double balance;
    
public:
    BankAccount() {
        accountNumber = "";
        password = "";
        balance = 0.0;
    }
    
    void setAccountNumber(string acc) { accountNumber = acc; }
    void setPassword(string pass) { password = pass; }
    void setBalance(double bal) {
        if (bal >= 0) {  
            balance = bal;
        }
    }
   
    string getAccountNumber() { return accountNumber; }
    string getPassword() { return password; }
    double getBalance() { return balance; }
    
    void depositMoney(double amount) {
        if (amount > 0) {
            balance = balance + amount;
            // Removed cout from here - will be shown in menu
        }
    }
    
    bool withdrawMoney(double amount) {
        if (amount <= 0) {
            return false;
        }
        if (balance >= amount) {
            balance = balance - amount;
            return true;
        } else {
            return false;
        }
    }

    double checkBalance() {
        return balance;
    }
};

class Customer : public Person, public BankAccount {
private:
    bool isVerified;
    
public:
    Customer() {
        isVerified = false;
     }
    
    void setVerified(bool v) { isVerified = v; }
    bool getVerified() { return isVerified; }
    
    void showDetails() override {
        cout << "================================" << endl;
        cout << "Name:           " << name << endl;
        cout << "Phone:          " << phone << endl;
        cout << "Address:        " << address << endl;
        cout << "Account Number: " << getAccountNumber() << endl;
        cout << "Balance:        Rs. " << formatAmount(getBalance()) << endl;
        cout << "Status:         " << (isVerified ? "Verified" : "Pending") << endl;
        cout << "================================" << endl;
    }

    string formatAmount(double amount) {
        long long wholeAmount = (long long)amount;
        string result = to_string(wholeAmount);
        int insertPosition = result.length() - 3;
        
        while (insertPosition > 0) {
            result.insert(insertPosition, ",");
            insertPosition -= 3;
        }
        
        return result;
    }

    void saveToFile(ofstream &file) {
        // Write name
        size_t nameLen = name.length();
        file.write((char*)&nameLen, sizeof(nameLen));
        file.write(name.c_str(), nameLen);
        
        // Write phone
        size_t phoneLen = phone.length();
        file.write((char*)&phoneLen, sizeof(phoneLen));
        file.write(phone.c_str(), phoneLen);
        
        // Write address
        size_t addressLen = address.length();
        file.write((char*)&addressLen, sizeof(addressLen));
        file.write(address.c_str(), addressLen);
        
        // Write account number
        string accNum = getAccountNumber();
        size_t accLen = accNum.length();
        file.write((char*)&accLen, sizeof(accLen));
        file.write(accNum.c_str(), accLen);
        
        // Write password
        string pass = getPassword();
        size_t passLen = pass.length();
        file.write((char*)&passLen, sizeof(passLen));
        file.write(pass.c_str(), passLen);
        
        // Write balance
        double bal = getBalance();
        file.write((char*)&bal, sizeof(bal));
        
        // Write verified status
        file.write((char*)&isVerified, sizeof(isVerified));
    }
    
    void loadFromFile(ifstream &file) {
        // Read name
        size_t nameLen;
        file.read((char*)&nameLen, sizeof(nameLen));
        char* nameBuf = new char[nameLen + 1];
        file.read(nameBuf, nameLen);
        nameBuf[nameLen] = '\0';
        name = nameBuf;
        delete[] nameBuf;
        
        // Read phone
        size_t phoneLen;
        file.read((char*)&phoneLen, sizeof(phoneLen));
        char* phoneBuf = new char[phoneLen + 1];
        file.read(phoneBuf, phoneLen);
        phoneBuf[phoneLen] = '\0';
        phone = phoneBuf;
        delete[] phoneBuf;
        
        // Read address
        size_t addressLen;
        file.read((char*)&addressLen, sizeof(addressLen));
        char* addressBuf = new char[addressLen + 1];
        file.read(addressBuf, addressLen);
        addressBuf[addressLen] = '\0';
        address = addressBuf;
        delete[] addressBuf;
        
        // Read account number
        size_t accLen;
        file.read((char*)&accLen, sizeof(accLen));
        char* accBuf = new char[accLen + 1];
        file.read(accBuf, accLen);
        accBuf[accLen] = '\0';
        setAccountNumber(accBuf);
        delete[] accBuf;
        
        // Read password
        size_t passLen;
        file.read((char*)&passLen, sizeof(passLen));
        char* passBuf = new char[passLen + 1];
        file.read(passBuf, passLen);
        passBuf[passLen] = '\0';
        setPassword(passBuf);
        delete[] passBuf;
        
        // Read balance
        double bal;
        file.read((char*)&bal, sizeof(bal));
        setBalance(bal);
        
        // Read verified status
        file.read((char*)&isVerified, sizeof(isVerified));
    }
};

class Transaction {
protected:
    string type;      
    double amount;   
    
public:
    Transaction(string t, double a) {
        type = t;
        amount = a;
    }
    
    virtual void display() {
        cout << "Transaction: " << type << " | Amount: Rs. " << amount << endl;
    }
    
    virtual ~Transaction() {}
};

class DepositTransaction : public Transaction {
public:
    DepositTransaction(double a) : Transaction("Deposit", a) {}
    
    void display() override {
        long long wholeAmount = (long long)amount;
        string result = to_string(wholeAmount);
        int insertPosition = result.length() - 3;
        
        while (insertPosition > 0) {
            result.insert(insertPosition, ",");
            insertPosition -= 3;
        }
        
        cout << "DEPOSIT  | Rs. " << result << endl;
    }
};

class WithdrawTransaction : public Transaction {
public:
    WithdrawTransaction(double a) : Transaction("Withdraw", a) {}
    
    void display() override {
        long long wholeAmount = (long long)amount;
        string result = to_string(wholeAmount);
        int insertPosition = result.length() - 3;
        
        while (insertPosition > 0) {
            result.insert(insertPosition, ",");
            insertPosition -= 3;
        }
        
        cout << "WITHDRAW | Rs. " << result << endl;
    }
};


class BankSystem {
private:
    vector<Customer> customers;  
    vector<Transaction*> transactionHistory;  
    
    string adminUsername;
    string adminPassword;
    
    string customerFile;
    
public:
    BankSystem() {
        adminUsername = "Bank";
        adminPassword = "@123as";
        customerFile = "customers.dat";  // Changed to .dat for binary
        
        loadCustomersFromFile();
    }
    
    ~BankSystem() {
        saveCustomersToFile();
        
        for (int i = 0; i < transactionHistory.size(); i++) {
            delete transactionHistory[i];
        }
    }

    // NEW FUNCTION: Format number with commas (10,000 instead of 10000.00)
    string formatAmount(double amount) {
        long long wholeAmount = (long long)amount;  // Remove decimal part
        string result = to_string(wholeAmount);
        int insertPosition = result.length() - 3;
        
        while (insertPosition > 0) {
            result.insert(insertPosition, ",");
            insertPosition -= 3;
        }
        
        return result;
    }
    
    // NEW FUNCTION: Get valid amount (digits only, no decimals)
    double getValidAmount() {
        string input;
        double amount;
        
        while (true) {
            cin >> input;
            
            // Check if input contains only digits
            bool validInput = true;
            for (int i = 0; i < input.length(); i++) {
                if (input[i] < '0' || input[i] > '9') {
                    validInput = false;
                    break;
                }
            }
            
            if (!validInput) {
                cout << "Invalid! Enter digits only (no decimals): Rs. ";
                continue;
            }
            
            // Convert to double
            amount = stod(input);
            
            if (amount <= 0) {
                cout << "Amount must be greater than zero: Rs. ";
            } else {
                return amount;
            }
        }
    }
    
    // Clear screen function
    void clearScreen() {
        #ifdef _WIN32
            system("cls"); 
    
        #endif
    }

    // NEW FUNCTION: Get hidden password input
    string getHiddenPassword() {
        string password = "";
        char ch;
        
        while (true) {
            ch = _getch();  // Get character without echoing
            
            if (ch == 13) {  // Enter key
                cout << endl;
                break;
            }
            else if (ch == 8) {  // Backspace
                if (!password.empty()) {
                    password.pop_back();
                    cout << "\b \b";  // Erase last asterisk
                }
            }
            else {
                password += ch;
                cout << '*';  // Display asterisk
            }
        }
        
        return password;
    }
    
    // NEW FUNCTION: Validate phone number (only 10 digits)
    bool isValidPhone(string phone) {
        // Check if length is exactly 10
        if (phone.length() != 10) {
            cout << "Phone number must be exactly 10 digits!" << endl;
            return false;
        }
        
        // Check if all characters are digits
        for (int i = 0; i < phone.length(); i++) {
            if (phone[i] < '0' || phone[i] > '9') {
                cout << "Phone number must contain only digits!" << endl;
                return false;
            }
        }
        
        return true;
    }
    
    // NEW FUNCTION: Get valid phone number input
    string getValidPhone() {
        string phone;
        while (true) {
            cout << "Enter Phone (10 digits): ";
            cin >> phone;
            
            if (isValidPhone(phone)) {
                return phone;
            }
            // Loop continues if validation fails
        }
    }

    void addToHistory(Transaction* trans) {
        if (transactionHistory.size() >= 10) {
            delete transactionHistory[0];  
            transactionHistory.erase(transactionHistory.begin());
        }
        transactionHistory.push_back(trans);
    }
    
    string generateAccountNumber() {
        int maxNumber = 999; 
        
        for (int i = 0; i < customers.size(); i++) {
            string accNum = customers[i].getAccountNumber();
            if (accNum.length() > 3) {
                int num = stoi(accNum.substr(3));  
                if (num > maxNumber) {
                    maxNumber = num;
                }
            }
        }
        
        return "ACC" + to_string(maxNumber + 1);
    }
    
    bool phoneExists(string phone) {
        for (int i = 0; i < customers.size(); i++) {
            if (customers[i].getPhone() == phone) {
                return true;
            }
        }
        return false;
    }
    
    bool isValidPassword(string pass) {
        if (pass.length() < 6) {
            cout << "Password must be at least 6 characters!" << endl;
            return false;
        }
        
        bool hasDigit = false;
        for (int i = 0; i < pass.length(); i++) {
            if (pass[i] >= '0' && pass[i] <= '9') {
                hasDigit = true;
                break;
            }
        }
        
        if (!hasDigit) {
            cout << "Password must contain at least one digit!" << endl;
            return false;
        }
        
        return true;
    }
    
    int getValidChoice(int min, int max) {
        int choice;
        while (true) {
            cin >> choice;
            
            if (cin.fail()) {
                cin.clear(); 
                cin.ignore(10000, '\n');  
                cout << "Invalid! Enter a number (" << min << "-" << max << "): ";
            } 
            else if (choice < min || choice > max) {
                cout << "Enter number between " << min << " and " << max << ": ";
            } 
            else {
                return choice;  
            }
        }
    }

    
    void saveCustomersToFile() {
        ofstream file(customerFile);
        if (file.is_open()) {
            for (int i = 0; i < customers.size(); i++) {
                customers[i].saveToFile(file);
            }
            file.close();
        }
    }
    
    void loadCustomersFromFile() {
        ifstream file(customerFile);
        if (file.is_open()) {
            customers.clear();
            while (file.peek() != EOF) {
                Customer customer;
                customer.loadFromFile(file);
                customers.push_back(customer);
            }
            file.close();
            if (customers.size() > 0) {
                cout << "Loaded " << customers.size() << " customers!" << endl;
            }
        }
    }
    
    bool adminLogin() {
        string username, password;
        int attempts = 0;
        const int MAX_ATTEMPTS = 3;
        
        while (attempts < MAX_ATTEMPTS) {
            clearScreen();  // Clear screen
            cout << "\n========== ADMIN LOGIN ==========" << endl;
            cout << "Attempt " << (attempts + 1) << " of " << MAX_ATTEMPTS << endl;
            cout << "Username: ";
            cin >> username;
            cout << "Password: ";
            password = getHiddenPassword();  // CHANGED: Hidden password input
            
            if (username == adminUsername && password == adminPassword) {
                cout << "\nLogin Successful!" << endl;
                cout << "Press any key to continue...";
                _getch();
                return true;
            } else {
                attempts++;
                if (attempts < MAX_ATTEMPTS) {
                    cout << "\nWrong username or password!" << endl;
                    cout << "You have " << (MAX_ATTEMPTS - attempts) << " attempt(s) remaining." << endl;
                    cout << "Press any key to continue...";
                    _getch();
                } else {
                    cout << "\nWrong username or password!" << endl;
                    cout << "Maximum login attempts exceeded! Access denied." << endl;
                    cout << "Press any key to continue...";
                    _getch();
                }
            }
        }
        
        return false;
    }
    
    void registerCustomer() {
        Customer newCustomer;
        string name, phone, address, password, confirmPass;
        
        clearScreen();  // Clear screen
        cout << "\n*********** NEW CUSTOMER REGISTRATION **********" << endl;
        cout << "************** KYC FORM **************" << endl;
        
        cout << "Enter Name: ";
        cin.ignore();
        getline(cin, name);
        
        // CHANGED: Use validation function for phone
        phone = getValidPhone();
        if (phoneExists(phone)) {
            cout << "\nThis phone number is already registered!" << endl;
            cout << "Press any key to continue...";
            _getch();
            return;
        }
        
        cin.ignore();
        cout << "Enter Address: ";
        getline(cin, address);
        
        // CHANGED: Hidden password input
        while (true) {
            cout << "Create Password (min 6 chars, must have a digit): ";
            password = getHiddenPassword();
            
            if (!isValidPassword(password)) {
                continue; 
            }
            
            cout << "Confirm Password: ";
            confirmPass = getHiddenPassword();
            
            if (password != confirmPass) {
                cout << "Passwords do not match! Try again." << endl;
                continue;
            }
            
            break;  
        }
        
        newCustomer.setName(name);
        newCustomer.setPhone(phone);
        newCustomer.setAddress(address);
        newCustomer.setPassword(password);
        newCustomer.setAccountNumber(generateAccountNumber());
        newCustomer.setBalance(0);
        newCustomer.setVerified(false);
        
        customers.push_back(newCustomer);
        saveCustomersToFile();
        
        cout << "\n========================================" << endl;
        cout << "Registration Successful!" << endl;
        cout << "Your Account Number: " << newCustomer.getAccountNumber() << endl;
        cout << "Please wait for admin to verify your account." << endl;
        cout << "========================================" << endl;
        cout << "Press any key to continue...";
        _getch();
    }
    
    int customerLogin() {
        string phone, password;
        int attempts = 0;
        const int MAX_ATTEMPTS = 3;
        char retry;
        
        while (attempts < MAX_ATTEMPTS) {
            clearScreen();  // Clear screen
            cout << "\n********* CUSTOMER LOGIN **********" << endl;
            cout << "Attempt " << (attempts + 1) << " of " << MAX_ATTEMPTS << endl;
            
            // CHANGED: Validate phone number during login
            phone = getValidPhone();
            
            cout << "Enter Password: ";
            password = getHiddenPassword();  // CHANGED: Hidden password input
            
            for (int i = 0; i < customers.size(); i++) {
                if (customers[i].getPhone() == phone && 
                    customers[i].getPassword() == password) {
                    
                    if (!customers[i].getVerified()) {
                        cout << "\nYour account is not verified yet!" << endl;
                        cout << "Please wait for admin approval." << endl;
                        cout << "Press any key to continue...";
                        _getch();
                        return -1;
                    }
                    
                    cout << "\nLogin Successful!" << endl;
                    cout << "Press any key to continue...";
                    _getch();
                    return i;  
                }
            }
            
            attempts++;
            if (attempts < MAX_ATTEMPTS) {
                cout << "\nWrong phone or password!" << endl;
                cout << "You have " << (MAX_ATTEMPTS - attempts) << " attempt(s) remaining." << endl;
                cout << "Do you want to try again? (y/n): ";
                cin >> retry;
                
                if (retry != 'y' && retry != 'Y') {
                    return -1;
                }
            } else {
                cout << "\nWrong phone or password!" << endl;
                cout << "Maximum login attempts exceeded! Access denied." << endl;
                cout << "Press any key to continue...";
                _getch();
            }
        }
        
        return -1;  
    }
    
    void customerMenu(int index) {
        int choice;
        
        do {
            cout << "\n*********** CUSTOMER MENU ********" << endl;
            cout << "Welcome, " << customers[index].getName() << "..." << endl;
            cout << "\n1. Available Balance" << endl;
            cout << "2. Deposit Money" << endl;
            cout << "3. Withdraw Money" << endl;
            cout << "4. Modify Account" << endl;
            cout << "5. View My Details" << endl;
            cout << "6. View Transaction History" << endl;
            cout << "7. Logout" << endl;
            cout << "\nEnter choice (1-7): ";
            
            choice = getValidChoice(1, 7);
            
            switch (choice) {
                case 1: {
                    cout << "\nYour Available Balance: Rs. " << fixed << setprecision(2)
                         << customers[index].checkBalance() << endl;
                    break;
                }
                
                case 2: {
                    cout << "\nEnter amount to deposit: Rs. ";
                    double amount = getValidAmount();
                    customers[index].depositMoney(amount);
                    
                    Transaction* trans = new DepositTransaction(amount);
                    addToHistory(trans);
                    
                    saveCustomersToFile();
                    
                    cout << "New Balance: Rs. " << fixed << setprecision(2)
                         << customers[index].checkBalance() << endl;
                    break;
                }
                
                case 3: {
                    cout << "\nEnter amount to withdraw: Rs. ";
                    double amount = getValidAmount();
                    
                    if (customers[index].withdrawMoney(amount)) {
                        Transaction* trans = new WithdrawTransaction(amount);
                        addToHistory(trans);
                    }
                    
                    saveCustomersToFile();
                    
                    cout << "Current Balance: Rs. " << fixed << setprecision(2)
                         << customers[index].checkBalance() << endl;
                    break;
                }
                
                case 4: {
                    int modifyChoice;
                    cout << "\n********* MODIFY ACCOUNT ********" << endl;
                    cout << "1. Change Phone Number" << endl;
                    cout << "2. Change Address" << endl;
                    cout << "3. Change Password" << endl;
                    cout << "4. Back to Menu" << endl;
                    cout << "\nEnter choice (1-4): ";
                    
                    modifyChoice = getValidChoice(1, 4);
                    
                    if (modifyChoice == 1) {
                        // CHANGED: Validate new phone number
                        string newPhone = getValidPhone();
                        
                        if (phoneExists(newPhone)) {
                            cout << "This phone number is already registered!" << endl;
                        } else {
                            customers[index].setPhone(newPhone);
                            saveCustomersToFile();
                            cout << "Phone number updated successfully!" << endl;
                        }
                    }
                    else if (modifyChoice == 2) {
                        string newAddress;
                        cout << "\nEnter new address: ";
                        cin.ignore();
                        getline(cin, newAddress);
                        customers[index].setAddress(newAddress);
                        saveCustomersToFile();
                        cout << "Address updated successfully!" << endl;
                    }
                    else if (modifyChoice == 3) {
                        // CHANGED: Hidden password input for password change
                        string oldPass, newPass, confirmPass;
                        cout << "\nEnter current password: ";
                        oldPass = getHiddenPassword();
                        
                        if (oldPass != customers[index].getPassword()) {
                            cout << "Incorrect current password!" << endl;
                        } else {
                            while (true) {
                                cout << "Enter new password: ";
                                newPass = getHiddenPassword();
                                
                                if (!isValidPassword(newPass)) {
                                    continue;
                                }
                                
                                cout << "Confirm new password: ";
                                confirmPass = getHiddenPassword();
                                
                                if (newPass != confirmPass) {
                                    cout << "Passwords do not match! Try again." << endl;
                                    continue;
                                }
                                
                                customers[index].setPassword(newPass);
                                saveCustomersToFile();
                                cout << "Password changed successfully!" << endl;
                                break;
                            }
                        }
                    }
                    break;
                }
                
                case 5: {
                    customers[index].showDetails();
                    break;
                }
                
                case 6: {
                    if (transactionHistory.empty()) {
                        cout << "\nNo transactions yet!" << endl;
                    } else {
                        cout << "\n********** TRANSACTION HISTORY ********" << endl;
                    
                        for (int i = 0; i < transactionHistory.size(); i++) {
                            transactionHistory[i]->display();
                        }
                        cout << "***********************************" << endl;
                    }
                    break;
                }
                
                case 7:
                    cout << "\nLogged out successfully!" << endl;
                    break;
            }
            
        } while (choice != 7);
    }
    
    void adminMenu() {
        int choice;
        
        do {
            clearScreen();  // Clear screen
            cout << "\n********* ADMIN MENU *********" << endl;
            cout << "\n1. View All Customers" << endl;
            cout << "2. Verify Customer Account" << endl;
            cout << "3. Delete Customer" << endl;
            cout << "4. Logout" << endl;
            cout << "\nEnter choice (1-4): ";
            
            choice = getValidChoice(1, 4);
            
            switch (choice) {
                case 1: {
                    clearScreen();
                    if (customers.empty()) {
                        cout << "\nNo customers in system!" << endl;
                    } else {
                        cout << "\n========== ALL CUSTOMERS ==========" << endl;
                        for (int i = 0; i < customers.size(); i++) {
                            cout << "\nCustomer " << (i + 1) << ":" << endl;
                            customers[i].showDetails();
                        }
                    }
                    cout << "\nPress any key to continue...";
                    _getch();
                    break;
                }
                
                case 2: {
                    clearScreen();
                    cout << "\n===== VERIFY CUSTOMER ACCOUNT =====" << endl;
                    string accNum;
                    cout << "Enter Account Number to verify: ";
                    cin >> accNum;
                    
                    bool found = false;
                    for (int i = 0; i < customers.size(); i++) {
                        if (customers[i].getAccountNumber() == accNum) {
                            if (customers[i].getVerified()) {
                                cout << "\nAccount is already verified!" << endl;
                            } else {
                                customers[i].setVerified(true);
                                saveCustomersToFile();
                                cout << "\nAccount verified successfully!" << endl;
                            }
                            found = true;
                            break;
                        }
                    }
                    
                    if (!found) {
                        cout << "\nAccount not found!" << endl;
                    }
                    cout << "\nPress any key to continue...";
                    _getch();
                    break;
                }
                
                case 3: {
                    clearScreen();
                    cout << "\n======== DELETE CUSTOMER ========" << endl;
                    string accNum;
                    cout << "Enter Account Number to delete: ";
                    cin >> accNum;
                    
                    bool found = false;
                    for (int i = 0; i < customers.size(); i++) {
                        if (customers[i].getAccountNumber() == accNum) {
                            cout << "\nDeleting customer: " << customers[i].getName() << endl;
                            cout << "Are you sure? (yes/no): ";
                            string confirm;
                            cin >> confirm;
                            
                            if (confirm == "yes" || confirm == "y") {
                                customers.erase(customers.begin() + i);
                                saveCustomersToFile();
                                cout << "\nCustomer deleted successfully!" << endl;
                            } else {
                                cout << "\nDeletion cancelled." << endl;
                            }
                            found = true;
                            break;
                        }
                    }
                    
                    if (!found) {
                        cout << "\nAccount not found!" << endl;
                    }
                    cout << "\nPress any key to continue...";
                    _getch();
                    break;
                }
                
                case 4:
                    cout << "\nLogged out successfully!" << endl;
                    cout << "Press any key to continue...";
                    _getch();
                    break;
            }
            
        } while (choice != 4);
    }
    
    void customerSection() {
        int choice;
        
        clearScreen();  // Clear screen
        cout << "\n********* CUSTOMER SECTION *********" << endl;
        cout << "1. I have an account (Login)" << endl;
        cout << "2. I don't have an account (Fill KYC Form)" << endl;
        cout << "3. Back to Main Menu" << endl;
        cout << "\nEnter choice (1-3): ";
        
        choice = getValidChoice(1, 3);
        
        switch (choice) {
            case 1: {
                // Existing customer - Login
                int index = customerLogin();
                if (index >= 0) {
                    customerMenu(index);
                }
                break;
            }
            
            case 2:
                // New customer - KYC Form
                registerCustomer();
                break;
                
            case 3:
                // Back to main menu
                break;
        }
    }
    
    void start() {
        int choice;
        
        clearScreen();  // Clear screen at start
        cout << "********************************" << endl;
        cout << "   BANK MANAGEMENT SYSTEM" << endl;
        cout << "********************************" << endl;
        cout << "\nPress any key to continue...";
        _getch();
        
        do {
            clearScreen();  // Clear screen
            cout << "\n********** MAIN MENU ********" << endl;
            cout << "1. Admin Login" << endl;
            cout << "2. Customer Login" << endl;
            cout << "3. Exit" << endl;
            cout << "\nEnter choice (1-3): ";
            
            choice = getValidChoice(1, 3);
            
            switch (choice) {
                case 1:
                    if (adminLogin()) {
                        adminMenu();
                    }
                    break;
                    
                case 2:
                    customerSection();
                    break;
                    
                case 3:
                    clearScreen();
                    cout << "\n================================" << endl;
                    cout << "Thank you for using our Bank System!" << endl;
                    cout << "================================" << endl;
                    break;
            }
            
        } while (choice != 3);
    }
};


int main() {
    BankSystem bank;  
    bank.start();   
    return 0;
}