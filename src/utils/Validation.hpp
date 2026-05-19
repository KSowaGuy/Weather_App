#ifndef VALIDATION_HPP
#define VALIDATION_HPP

#include <string>
#include <cctype>
#include <ranges>
#include <vector>

// Input validation helpers.

inline bool isValidUsername(
    const std::string& username
) {

    if (username.empty() || username.size() > 32) {
        return false;
    }

    return std::ranges::all_of(
        username,
        [](unsigned char c) {
            return std::isalnum(c)
                || c == '_'
                || c == '-';
        }
    );
}

inline bool isValidPassword(
    const std::string& password
) {

    // Minimum length
    if (password.size() < 10 ||
        password.size() > 128) {

        return false;
    }

    bool hasUpper = false;
    bool hasLower = false;
    bool hasDigit = false;
    bool hasSpecial = false;

    constexpr std::string_view specialChars =
        "!@#$%^&*()-_=+[]{}|;:',.<>?/`~";

    for (unsigned char c : password) {

        if (std::isupper(c)) {
            hasUpper = true;
        }

        else if (std::islower(c)) {
            hasLower = true;
        }

        else if (std::isdigit(c)) {
            hasDigit = true;
        }

        else if (
            specialChars.find(
                static_cast<char>(c)
            ) != std::string_view::npos
        ) {
            hasSpecial = true;
        }
    }

    // Basic common password blacklist
    static const std::vector<std::string>
    commonPasswords = {
        "Password123!",
        "123456789",
        "qwerty123",
        "admin123",
        "password"
    };

    for (const auto& common : commonPasswords) {

        if (password == common) {
            return false;
        }
    }

    return hasUpper
        && hasLower
        && hasDigit
        && hasSpecial;
}

inline bool isValidCity(
    const std::string& city
) {

    if (city.empty() || city.size() > 100) {
        return false;
    }

    return std::ranges::all_of(
        city,
        [](unsigned char c) {
            return std::isalpha(c)
                || std::isspace(c)
                || c == '-';
        }
    );
}

#endif