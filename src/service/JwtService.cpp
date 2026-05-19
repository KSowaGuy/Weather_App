#include "JwtService.hpp"
#include <jwt-cpp/jwt.h>
#include "config/Config.hpp"
#include <chrono>

std::string JwtService::generateToken(int userId) {
    auto now = std::chrono::system_clock::now();
    auto exp = now + std::chrono::seconds(Config::Auth::JWT_EXPIRY_SECONDS);

    return jwt::create()
        .set_issuer("weather_app")
        .set_type("JWS")
        .set_issued_at(now)
        .set_expires_at(exp)
        .set_payload_claim("user_id", jwt::claim(std::to_string(userId)))
        .sign(jwt::algorithm::hs256{Config::Auth::jwtSecret()});
}

std::optional<int> JwtService::verifyToken(
    const std::string& token
) {

    try {

        auto decoded = jwt::decode(token);

        jwt::verify()
            .allow_algorithm(
                jwt::algorithm::hs256{Config::Auth::jwtSecret()})
            .with_issuer("weather_app")
            .verify(decoded);

        return std::stoi(
            decoded
                .get_payload_claim("user_id")
                .as_string()
        );

    } catch (const std::exception& e) {

        std::cerr
            << "[JWT VERIFY ERROR] "
            << e.what()
            << "\n";

        return std::nullopt;
    }
}