#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <limits>

class Account {
private:
    int accountNumber;
    char name[50];
    double balance;

public:
    // Default constructor required for file reading
    Account() : accountNumber(0), balance(0.0) {
        name[0] = '\0';
    }

    // Function to collect new account details
    void createAccount() {
        std::cout << "\nEnter Account Number: ";
        while (!(std::cin >> accountNumber)) {
            std::cout << "Invalid input. Enter a numeric Account Number: ";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cin.ignore(); // Clear newline character

        std::cout << "Enter Account Holder Name: ";
        std::cin.getline(name, 50);

        std::cout << "Enter Initial Deposit Amount: $";
        while (!(std::cin >> balance) || balance < 0) {
            std::cout << "Invalid amount. Enter a positive initial deposit: $";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }
        std::cout << "\nAccount Created Successfully!\n";
    }

    // Function to display account data
    void showAccount() const {
        std::cout << "\n-----------------------------------";
        std::cout << "\nAccount Number : " << accountNumber;
        std::cout << "\nAccount Holder : " << name;
        std::cout << "\nCurrent Balance: $" << std::fixed << std::setprecision(2) << balance;
        std::cout << "\n-----------------------------------\n";
    }

    // Mutator functions for transactions
    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            std::cout << "\n$" << amount << " deposited successfully.";
        }
    }

    bool withdraw(double amount) {
        if (amount > balance) {
            std::cout << "\nInsufficient balance! Transaction failed.";
            return false;
        }
        if (amount <= 0) {
            std::cout << "\nInvalid withdrawal amount.";
            return false;
        }
        balance -= amount;
        std::cout << "\n$" << amount << " withdrawn successfully.";
        return true;
    }

    // Accessor function
    int getAccountNumber() const {
        return accountNumber;
    }
};

// Global helper functions for File Handling
void writeAccountToFile();
void displayAccountDetails(int accNum);
void performTransaction(int accNum, int actionType); // 1 = Deposit, 2 = Withdraw

const std::string FILE_NAME = "bank_data.dat";

int main() {
    int choice;
    int accNum;

    do {
        std::cout << "\n===================================";
        std::cout << "\n      BANK MANAGEMENT SYSTEM       ";
        std::cout << "\n===================================";
        std::cout << "\n1. Open New Account";
        std::cout << "\n2. Balance Inquiry";
        std::cout << "\n3. Deposit Money";
        std::cout << "\n4. Withdraw Money";
        std::cout << "\n5. Exit";
        std::cout << "\n===================================";
        std::cout << "\nChoose an option (1-5): ";
        
        if (!(std::cin >> choice)) {
            std::cout << "Invalid input. Please enter a number between 1 and 5.\n";
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                writeAccountToFile();
                break;
            case 2:
                std::cout << "\nEnter Account Number: ";
                std::cin >> accNum;
                displayAccountDetails(accNum);
                break;
            case 3:
                std::cout << "\nEnter Account Number: ";
                std::cin >> accNum;
                performTransaction(accNum, 1);
                break;
            case 4:
                std::cout << "\nEnter Account Number: ";
                std::cin >> accNum;
                performTransaction(accNum, 2);
                break;
            case 5:
                std::cout << "\nThank you for using our banking system. Goodbye!\n";
                break;
            default:
                std::cout << "\nInvalid choice! Please select an option from 1 to 5.\n";
        }
    } while (choice != 5);

    return 0;
}

// Function to write a record into the binary file
void writeAccountToFile() {
    Account acc;
    acc.createAccount();

    std::ofstream outFile(FILE_NAME, std::ios::binary | std::ios::app);
    if (!outFile) {
        std::cout << "Error opening database file. Action aborted.\n";
        return;
    }

    outFile.write(reinterpret_cast<char*>(&acc), sizeof(Account));
    outFile.close();
}

// Function to read and display a specific record from the binary file
void displayAccountDetails(int accNum) {
    Account acc;
    std::ifstream inFile(FILE_NAME, std::ios::binary);
    bool found = false;

    if (!inFile) {
        std::cout << "Database file empty or missing. Please create an account first.\n";
        return;
    }

    while (inFile.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        if (acc.getAccountNumber() == accNum) {
            acc.showAccount();
            found = true;
            break;
        }
    }
    inFile.close();

    if (!found) {
        std::cout << "\nAccount Number " << accNum << " does not exist.\n";
    }
}

// Function to update record balances for deposits and withdrawals
void performTransaction(int accNum, int actionType) {
    Account acc;
    std::fstream file(FILE_NAME, std::ios::binary | std::ios::in | std::ios::out);
    bool found = false;

    if (!file) {
        std::cout << "Database file empty or missing. Please create an account first.\n";
        return;
    }

    // Loop through the file records
    while (file.read(reinterpret_cast<char*>(&acc), sizeof(Account))) {
        if (acc.getAccountNumber() == accNum) {
            found = true;
            acc.showAccount();

            if (actionType == 1) { // Deposit
                double amount;
                std::cout << "Enter amount to deposit: $";
                std::cin >> amount;
                acc.deposit(amount);
            } 
            else if (actionType == 2) { // Withdraw
                double amount;
                std::cout << "Enter amount to withdraw: $";
                std::cin >> amount;
                if (!acc.withdraw(amount)) {
                    file.close();
                    return; // Stop if transaction fails due to validation
                }
            }

            // Move the file pointer back to the start of the current record block
            int pos = (-1) * static_cast<int>(sizeof(Account));
            file.seekp(pos, std::ios::cur);
            
            // Overwrite the old record data with the updated balance
            file.write(reinterpret_cast<char*>(&acc), sizeof(Account));
            std::cout << "\nAccount updated securely in persistent storage.\n";
            break;
        }
    }
    file.close();

    if (!found) {
        std::cout << "\nAccount Number " << accNum << " does not exist.\n";
    }
}
