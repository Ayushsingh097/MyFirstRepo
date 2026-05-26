#ifndef ATM_MINI_PROJECT_DATA_H
#define ATM_MINI_PROJECT_DATA_H

#include <vector>
#include "user.h"

namespace ATM {
namespace Data {
    bool ensureDataFile();
    bool loadUsers(std::vector<User>& users);
    bool saveUsers(const std::vector<User>& users);
    int findUserIndex(const std::vector<User>& users, int accountNumber);
}
}

#endif // ATM_MINI_PROJECT_DATA_H
