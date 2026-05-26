#include "atm.h"
#include "data.h"
#include <iostream>
#include <limits>
#include <string>
#include <vector>

namespace ATM {
namespace Internal {
    void clearInput() {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    int readInt(const std::string& prompt) {
        int value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                clearInput();
                return value;
            }
            std::cout << "Invalid input. Please enter a number.\n";
            clearInput();
        }
    }

    double readDouble(const std::string& prompt) {
        double value;
        while (true) {
            std::cout << prompt;
            if (std::cin >> value) {
                clearInput();
                return value;
            }
            std::cout << "Invalid input. Please enter a decimal number.\n";
            clearInput();
        }
    }

    std::string readLine(const std::string& prompt) {
        std::cout << prompt;
        std::string value;
        std::getline(std::cin, value);
        return value;
    }

    void pause() {
        std::cout << "Press Enter to continue...";
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    }

    void showHeader() {
        std::cout << "\n==== ATM Mini Project ====" << std::endl;
    }

    void showMainMenu() {
        std::cout << "\n1. Admin login\n";
        std::cout << "2. Common user login\n";
        std::cout << "0. Exit\n";
        std::cout << "Choose an option: ";
    }

    int authenticateUser(const std::vector<User>& users, const std::string& expectedType) {
        for (int attempt = 0; attempt < 3; ++attempt) {
            int account = readInt("Enter account number: ");
            int pin = readInt("Enter PIN: ");
            int index = Data::findUserIndex(users, account);
            if (index >= 0 && users[index].type == expectedType && users[index].pin == pin) {
                return index;
            }
            std::cout << "Authentication failed. " << (2 - attempt) << " attempts remaining.\n";
        }
        return -1;
    }

    void showUserInfo(const User& user) {
        std::cout << "\nAccount: " << user.accountNumber << "\n";
        std::cout << "Name: " << user.name << "\n";
        std::cout << "Type: " << user.type << "\n";
        std::cout << "Balance: $" << user.balance << "\n";
    }

    void changeUserPin(User& user) {
        int newPin = readInt("Enter new PIN: ");
        user.pin = newPin;
        std::cout << "PIN updated successfully.\n";
    }

    void commonUserMenu(User& user, std::vector<User>& users, int userIndex) {
        while (true) {
            std::cout << "\nCommon User Menu:\n";
            std::cout << "1. View balance\n";
            std::cout << "2. Deposit money\n";
            std::cout << "3. Withdraw money\n";
            std::cout << "4. Change PIN\n";
            std::cout << "0. Logout\n";
            int choice = readInt("Choose an option: ");
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    showUserInfo(user);
                    break;
                case 2: {
                    double amount = readDouble("Enter deposit amount: ");
                    if (amount > 0.0) {
                        user.balance += amount;
                        users[userIndex] = user;
                        Data::saveUsers(users);
                        std::cout << "Deposit completed.\n";
                    } else {
                        std::cout << "Amount must be positive.\n";
                    }
                    break;
                }
                case 3: {
                    double amount = readDouble("Enter withdrawal amount: ");
                    if (amount <= 0.0) {
                        std::cout << "Amount must be positive.\n";
                    } else if (amount > user.balance) {
                        std::cout << "Insufficient balance.\n";
                    } else {
                        user.balance -= amount;
                        users[userIndex] = user;
                        Data::saveUsers(users);
                        std::cout << "Withdrawal completed.\n";
                    }
                    break;
                }
                case 4:
                    changeUserPin(user);
                    users[userIndex] = user;
                    Data::saveUsers(users);
                    break;
                default:
                    std::cout << "Invalid option. Try again.\n";
            }
        }
    }

    void adminUserList(const std::vector<User>& users) {
        std::cout << "\nStored users:\n";
        for (const auto& user : users) {
            std::cout << "- Account " << user.accountNumber << ", " << user.name << ", type=" << user.type << ", balance=$" << user.balance << "\n";
        }
    }

    void createUser(std::vector<User>& users) {
        int account = readInt("Enter new account number: ");
        if (Data::findUserIndex(users, account) >= 0) {
            std::cout << "Account already exists.\n";
            return;
        }
        std::string name = readLine("Enter user name: ");
        std::string type;
        while (true) {
            type = readLine("Enter user type (common/admin): ");
            if (type == "common" || type == "admin") {
                break;
            }
            std::cout << "Please type 'common' or 'admin'.\n";
        }
        int pin = readInt("Enter PIN for new user: ");
        double balance = readDouble("Enter starting balance: ");
        users.push_back({account, name, type, pin, balance});
        Data::saveUsers(users);
        std::cout << "User added successfully.\n";
    }

    void removeUser(std::vector<User>& users) {
        int account = readInt("Enter account number to remove: ");
        int index = Data::findUserIndex(users, account);
        if (index < 0) {
            std::cout << "Account not found.\n";
            return;
        }
        users.erase(users.begin() + index);
        Data::saveUsers(users);
        std::cout << "User removed successfully.\n";
    }

    void updateBalance(std::vector<User>& users) {
        int account = readInt("Enter account number to update balance: ");
        int index = Data::findUserIndex(users, account);
        if (index < 0) {
            std::cout << "Account not found.\n";
            return;
        }
        double balance = readDouble("Enter new balance: ");
        users[index].balance = balance;
        Data::saveUsers(users);
        std::cout << "Balance updated successfully.\n";
    }

    void updatePin(std::vector<User>& users) {
        int account = readInt("Enter account number to change PIN: ");
        int index = Data::findUserIndex(users, account);
        if (index < 0) {
            std::cout << "Account not found.\n";
            return;
        }
        int pin = readInt("Enter new PIN: ");
        users[index].pin = pin;
        Data::saveUsers(users);
        std::cout << "PIN updated successfully.\n";
    }

    void adminMenu(std::vector<User>& users) {
        while (true) {
            std::cout << "\nAdmin Menu:\n";
            std::cout << "1. List all users\n";
            std::cout << "2. Add new user\n";
            std::cout << "3. Remove user\n";
            std::cout << "4. Update user balance\n";
            std::cout << "5. Change user PIN\n";
            std::cout << "0. Logout\n";
            int choice = readInt("Choose an option: ");
            if (choice == 0) {
                break;
            }
            switch (choice) {
                case 1:
                    adminUserList(users);
                    break;
                case 2:
                    createUser(users);
                    break;
                case 3:
                    removeUser(users);
                    break;
                case 4:
                    updateBalance(users);
                    break;
                case 5:
                    updatePin(users);
                    break;
                default:
                    std::cout << "Invalid option. Try again.\n";
            }
        }
    }
}

void runATM() {
    if (!Data::ensureDataFile()) {
        std::cout << "Unable to create or access the user data file.\n";
        return;
    }

    std::vector<User> users;
    if (!Data::loadUsers(users)) {
        std::cout << "Unable to load user data.\n";
        return;
    }

    while (true) {
        Internal::showHeader();
        Internal::showMainMenu();
        int choice = Internal::readInt("");
        if (choice == 0) {
            std::cout << "Exiting ATM. Goodbye!\n";
            break;
        }
        switch (choice) {
            case 1: {
                std::cout << "\nAdmin login selected.\n";
                int index = Internal::authenticateUser(users, "admin");
                if (index >= 0) {
                    Internal::adminMenu(users);
                } else {
                    std::cout << "Admin authentication failed.\n";
                }
                break;
            }
            case 2: {
                std::cout << "\nCommon user login selected.\n";
                int index = Internal::authenticateUser(users, "common");
                if (index >= 0) {
                    Internal::commonUserMenu(users[index], users, index);
                } else {
                    std::cout << "Common user authentication failed.\n";
                }
                break;
            }
            default:
                std::cout << "Invalid selection.\n";
        }
    }
}

} // namespace ATM
