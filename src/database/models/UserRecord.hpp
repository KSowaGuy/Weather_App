#ifndef DB_USER_RECORD_HPP
#define DB_USER_RECORD_HPP

#include <string>

// Pure data transfer object for DB layer
// No business logic, no authentication logic
struct UserRecord {
    int id;
    std::string username;
    std::string passwordHash;
};

#endif