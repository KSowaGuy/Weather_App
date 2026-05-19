#ifndef RATE_LIMITER_HPP
#define RATE_LIMITER_HPP

#include <string>
#include <unordered_map>
#include <chrono>

struct LoginAttempt {

    int failedAttempts = 0;

    std::chrono::steady_clock::time_point
        blockedUntil;
};

class RateLimiter {

private:

    std::unordered_map<std::string, LoginAttempt>
        attempts;

public:

    bool isBlocked(const std::string& ip);

    void recordFailure(const std::string& ip);

    void reset(const std::string& ip);
};

#endif
