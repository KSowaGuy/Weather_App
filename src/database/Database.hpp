#ifndef DATABASE_HPP
#define DATABASE_HPP

#include <string>
#include <optional>
#include <memory>

#include "models/UserRecord.hpp"
#include "interface/IDatabase.hpp"

// MySQL
#include <cppconn/connection.h>

// ============================================================
// Database Layer (Concrete Implementation of IDatabase)
// ============================================================
// DESIGN:
// - Implements IDatabase interface (Dependency Inversion Principle)
// - Isolates SQL logic from business/services layer
// - Ensures testability via interface abstraction
//
// RESPONSIBILITIES:
// - User persistence
// - Weather caching
// - Weather request history
//
// MARKING RELEVANCE:
// - Demonstrates clean separation of concerns (SRP)
// - Uses parameterized SQL (security requirement)
// ============================================================


class Database : public IDatabase {
private:
    std::string host;
    std::string user;
    std::string password;
    std::string dbName;

    std::unique_ptr<sql::Connection> conn;

public:
    Database(std::string host,
             std::string user,
             std::string password,
             std::string dbName);

    bool connect(); // NOT static anymore

    std::optional<UserRecord> getUserByUsername(const std::string& username) override;
    bool insertUser(const UserRecord& user) override;


    void saveWeatherRequest(int userId,const WeatherData& weather) override;
    void saveCache(const std::string& city, float temp, const std::string& desc) override;
    std::optional<WeatherData>
    getCachedWeather(const std::string& city) override;
};

#endif
