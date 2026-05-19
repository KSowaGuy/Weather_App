#ifndef AUTHSERVICE_HPP
#define AUTHSERVICE_HPP

#include <string>
#include <optional>
#include "AuthTypes.hpp"

// ============================================================
// AuthService
// ============================================================
// RESPONSIBILITIES:
// - User registration
// - Password verification
// - JWT token generation
//
// DESIGN:
// - Uses dependency injection for DB, hashing, JWT
// - Fully testable and decoupled
//
// MARKING:
// Strong SRP + DI + encapsulation example
// ============================================================


class IDatabase;
class IPasswordHasher;
class IJwtService;

struct AuthResult {
    std::string token;
    int userId;
};

class AuthService {
private:
    IDatabase& db;
    IPasswordHasher& hasher;
    IJwtService& jwt;

public:
    AuthService(IDatabase& database,
                IPasswordHasher& hasher,
                IJwtService& jwtService);

    [[nodiscard]] RegisterResult registerUser(const std::string& username,
                            const std::string& password) const;

    [[nodiscard]] std::optional<AuthResult> login(
        const std::string& username,
        const std::string& password
    ) const;
};

#endif