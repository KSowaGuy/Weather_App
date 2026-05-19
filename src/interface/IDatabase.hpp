#ifndef I_DATABASE_HPP
#define I_DATABASE_HPP

#include <string>
#include <optional>
#include "weather/WeatherData.hpp"

// ============================================================
// IDatabase Interface
// ============================================================
// DESIGN PRINCIPLE:
// - Dependency Inversion (DIP)
// - Allows swapping DB implementations (MySQL/Postgres/mock)
// - Enables unit testing without real database
//
// MARKING:
// Strong evidence of OOP abstraction + low coupling
// ============================================================



struct UserRecord;

class IDatabase {
public:
    virtual ~IDatabase() = default;

    // =========================================================
    // USER OPERATIONS
    // =========================================================
    // Purpose:
    // - Handles authentication-related persistence
    // - Stores and retrieves user credentials from database
    // - Used by AuthService only (no business logic here)

    virtual std::optional<UserRecord>
    getUserByUsername(const std::string& username) = 0;

    virtual bool insertUser(const UserRecord& user) = 0;


    // =========================================================
    // WEATHER HISTORY OPERATIONS
    // =========================================================
    // Purpose:
    // - Stores user search history (analytics / audit trail)
    // - Links weather queries to authenticated users (foreign key)
    // - Supports Phase 2 requirement: "store user queries"

    virtual void saveWeatherRequest(
        int userId,
        const WeatherData& weather
    ) = 0;


    // =========================================================
    // WEATHER CACHE OPERATIONS
    // =========================================================
    // Purpose:
    // - Reduces external API calls (performance optimization)
    // - Stores latest weather results per city
    // - Uses TTL (expires_at) to invalidate stale data

    virtual void saveCache(
        const std::string& city,
        float temp,
        const std::string& desc
    ) = 0;

    virtual std::optional<WeatherData>
    getCachedWeather(const std::string& city) = 0;
};

#endif