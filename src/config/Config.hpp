#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <cstdlib>
#include <stdexcept>
#include <string>
#include <string_view>

namespace Config {

    // =====================
    // ENVIRONMENT HELPERS
    // =====================

    inline std::string requireEnv(
        const char* key
    ) {

        const char* value =
            std::getenv(key);

        if (!value) {

            throw std::runtime_error(
                std::string(
                    "Missing environment variable: "
                ) + key
            );
        }

        return value;
    }

    // =====================
    // WEATHER API
    // =====================

    namespace Weather {

        inline constexpr std::string_view
        API_BASE_URL =
            "https://api.weatherapi.com/v1";

        inline constexpr std::string_view
        CURRENT_ENDPOINT =
            "/current.json";

        inline constexpr std::string_view
        FORECAST_ENDPOINT =
            "/forecast.json";

        inline constexpr std::string_view
        SEARCH_ENDPOINT =
            "/search.json";

        inline std::string apiKey() {

            return requireEnv(
                "WEATHER_API_KEY"
            );
        }
    }

    // =====================
    // DATABASE
    // =====================

    namespace Database {

        inline std::string host() {

            return requireEnv(
                "DB_HOST"
            );
        }

        inline std::string name() {

            return requireEnv(
                "DB_NAME"
            );
        }

        inline std::string user() {

            return requireEnv(
                "DB_USER"
            );
        }

        inline std::string password() {

            return requireEnv(
                "DB_PASSWORD"
            );
        }
    }

    // =====================
    // AUTH / SECURITY
    // =====================

    namespace Auth {

        inline constexpr int
        JWT_EXPIRY_SECONDS = 3600;

        inline constexpr int
        PASSWORD_HASH_MEMORY = 65536;

        inline constexpr int
        PASSWORD_HASH_ITERATIONS = 3;

        inline constexpr int
        PASSWORD_HASH_PARALLELISM = 1;

        inline constexpr int
        PASSWORD_SALT_SIZE = 16;

        inline std::string jwtSecret() {

            return requireEnv(
                "JWT_SECRET"
            );
        }
    }

    // =====================
    // HTTP CLIENT
    // =====================

    namespace Http {

        inline constexpr int
        TIMEOUT_SECONDS = 10;
    }

    // =====================
    // APPLICATION
    // =====================

    namespace App {

        inline constexpr
        std::string_view NAME =
            "Weather_App";

        inline constexpr
        std::string_view VERSION =
            "1.0";
    }

    // =====================
    // BUSINESS RULES
    // =====================

    namespace Rules {

        inline constexpr int
        MAX_CITY_LENGTH = 100;

        inline constexpr int
        CACHE_EXPIRY_SECONDS = 3600;
    }
}

#endif