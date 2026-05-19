#include "AuthService.hpp"

#include "interface/IDatabase.hpp"
#include "interface/IPasswordHasher.hpp"
#include "interface/IJwtService.hpp"

#include "database/models/UserRecord.hpp"
#include <iostream>

AuthService::AuthService(IDatabase& database,
                         IPasswordHasher& hasher,
                         IJwtService& jwtService)
        : db(database), hasher(hasher), jwt(jwtService) {}

RegisterResult AuthService::registerUser(
    const std::string& username,
    const std::string& password
) const {

    if (db.getUserByUsername(username)) {
        return RegisterResult::AlreadyExists;
    }

    UserRecord user;
    user.username = username;
    user.passwordHash = hasher.hash(password);

    if (!db.insertUser(user)) {
        return RegisterResult::Failed;
    }
    return RegisterResult::Success;
}

std::optional<AuthResult> AuthService::login(
    const std::string& username,
    const std::string& password
) const {

    auto user = db.getUserByUsername(username);
    if (!user) return std::nullopt;

    if (!hasher.verify(password, user->passwordHash))
        return std::nullopt;

    AuthResult result;
    result.userId = user->id;
    result.token = jwt.generateToken(user->id);
    
    return result;
}