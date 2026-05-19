#ifndef USER_HPP
#define USER_HPP

#include <string>

class User {
private:
    int id;
    std::string username;
    std::string passwordHash;

public:
    User(int id, const std::string& username, const std::string& passwordHash);

    [[nodiscard]] int getId() const;
    [[nodiscard]] const std::string& getUsername() const;
    [[nodiscard]] const std::string& getPasswordHash() const;
};

#endif