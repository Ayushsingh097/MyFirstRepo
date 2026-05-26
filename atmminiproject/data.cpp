#include "data.h"
#include <filesystem>
#include <fstream>
#include <iostream>
#include <sstream>

namespace ATM {
namespace Data {
    namespace {
        std::string getUserDataFilePath() {
            const std::string path1 = "data/users.txt";
            const std::string path2 = "atmminiproject/data/users.txt";
            if (std::filesystem::exists(path1) || std::filesystem::exists(std::filesystem::path(path1).parent_path())) {
                return path1;
            }
            return path2;
        }

        User parseUserLine(const std::string& line) {
            std::stringstream ss(line);
            std::string token;
            User user{};
            std::getline(ss, token, ',');
            user.accountNumber = std::stoi(token);
            std::getline(ss, user.name, ',');
            std::getline(ss, user.type, ',');
            std::getline(ss, token, ',');
            user.pin = std::stoi(token);
            std::getline(ss, token, ',');
            user.balance = std::stod(token);
            return user;
        }
    }

    bool ensureDataFile() {
        std::string path = getUserDataFilePath();
        std::filesystem::path filePath(path);
        std::filesystem::path dir = filePath.parent_path();

        if (!std::filesystem::exists(dir)) {
            std::filesystem::create_directories(dir);
        }

        if (!std::filesystem::exists(filePath)) {
            std::ofstream file(filePath);
            if (!file.is_open()) {
                return false;
            }
            file << "1001,John Doe,common,1234,500.50\n";
            file << "1002,Jane Smith,common,4321,1200.00\n";
            file << "9001,Bank Admin,admin,9999,0.00\n";
        }
        return true;
    }

    bool loadUsers(std::vector<User>& users) {
        users.clear();
        std::string path = getUserDataFilePath();
        std::ifstream file(path);
        if (!file.is_open()) {
            return false;
        }
        std::string line;
        while (std::getline(file, line)) {
            if (line.empty()) {
                continue;
            }
            try {
                users.push_back(parseUserLine(line));
            } catch (...) {
                continue;
            }
        }
        return true;
    }

    bool saveUsers(const std::vector<User>& users) {
        std::string path = getUserDataFilePath();
        std::ofstream file(path, std::ios::trunc);
        if (!file.is_open()) {
            return false;
        }
        for (const auto& user : users) {
            file << user.accountNumber << "," << user.name << "," << user.type << "," << user.pin << "," << user.balance << "\n";
        }
        return true;
    }

    int findUserIndex(const std::vector<User>& users, int accountNumber) {
        for (size_t i = 0; i < users.size(); ++i) {
            if (users[i].accountNumber == accountNumber) {
                return static_cast<int>(i);
            }
        }
        return -1;
    }
}
}
