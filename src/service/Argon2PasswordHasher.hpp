#ifndef ARGON2_PASSWORD_HASHER_HPP
#define ARGON2_PASSWORD_HASHER_HPP

#include "interface/IPasswordHasher.hpp"
#include <string>

class Argon2PasswordHasher : public IPasswordHasher {
public:
    std::string hash(const std::string& password) override;

    bool verify(const std::string& password,
                const std::string& storedHash) override;

    [[nodiscard]] std::string name() const override;
};

#endif