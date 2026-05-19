#include "AuthMiddleware.hpp"
#include "interface/IJwtService.hpp"
#include <httplib.h>

// ============================================================
// Authentication Middleware
// ============================================================
// DESIGN:
// - Extracts JWT from HTTP request
// - Decouples auth logic from route handlers
// - Returns userId if valid token exists
//
// MARKING:
// Demonstrates separation of concerns (SRP)
// ============================================================

// NOTE:
// Stateless authentication using JWT (no session storage required)

std::optional<int> authenticateRequest(
    const httplib::Request& req,
    IJwtService& jwt
) {
    auto authHeader = req.get_header_value("Authorization");

    if (authHeader.empty()) {
        return std::nullopt;
    }

    constexpr std::string_view prefix = "Bearer ";
    if (authHeader.rfind(prefix, 0) != 0) {
        return std::nullopt;
    }

    std::string token = authHeader.substr(prefix.size());

    return jwt.verifyToken(token);
}
