#ifndef ATM_MINI_PROJECT_USER_H
#define ATM_MINI_PROJECT_USER_H

#include <string>

namespace ATM {
    struct User {
        int accountNumber;
        std::string name;
        std::string type;
        int pin;
        double balance;
    };
}

#endif // ATM_MINI_PROJECT_USER_H
