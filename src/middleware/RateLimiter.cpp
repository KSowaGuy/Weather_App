#include "RateLimiter.hpp"

// DESIGN:
// Simple in-memory rate limiter for login protection
// Prevents brute-force attacks
// NOTE: could be upgraded to Redis in production




bool RateLimiter::isBlocked(
    const std::string& ip
) {

    auto it = attempts.find(ip);

    if (it == attempts.end()) {
        return false;
    }

    auto now =
        std::chrono::steady_clock::now();

    return now < it->second.blockedUntil;
}

void RateLimiter::recordFailure(
    const std::string& ip
) {

    auto& entry = attempts[ip];

    entry.failedAttempts++;

    if (entry.failedAttempts >= 5) {

        entry.blockedUntil =
            std::chrono::steady_clock::now()
            + std::chrono::minutes(5);
    }
}

void RateLimiter::reset(
    const std::string& ip
) {

    attempts.erase(ip);
}
