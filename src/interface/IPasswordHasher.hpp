#ifndef I_PASSWORD_HASHER_HPP
#define I_PASSWORD_HASHER_HPP

#include <string>

class IPasswordHasher {
public:
    virtual ~IPasswordHasher() = default;

    [[nodiscard]] virtual std::string hash(const std::string& password) = 0;
    [[nodiscard]] virtual bool verify(const std::string& password, const std::string& hash) = 0;
    [[nodiscard]] virtual std::string name() const = 0; // e.g. "argon2"
};

#endif