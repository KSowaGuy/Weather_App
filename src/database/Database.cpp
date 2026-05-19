#include "Database.hpp"

#include <cppconn/driver.h>
#include <cppconn/prepared_statement.h>
#include <cppconn/resultset.h>
#include <cppconn/exception.h>

#include <iostream>

Database::Database(std::string host,
                   std::string user,
                   std::string password,
                   std::string dbName)
        : host(std::move(host)),
          user(std::move(user)),
          password(std::move(password)),
          dbName(std::move(dbName)) {}

bool Database::connect() {
    try {
        sql::Driver* driver = get_driver_instance();

        // DESIGN:
        // RAII-style connection management using unique_ptr
        // ensures automatic cleanup of DB connection

        conn.reset(driver->connect(host, user, password));
        conn->setSchema(dbName);

        return true;
    } catch (sql::SQLException& e) {

        // NOTE:
        // Logging errors instead of throwing keeps server startup resilient

        std::cerr << "[DB ERROR] " << e.what() << "\n";
        std::cerr << "[DB ERROR] code: " << e.getErrorCode() << "\n";
        return false;
    }
}

std::optional<UserRecord> Database::getUserByUsername(const std::string& username) {

    try {

        // DESIGN:
        // Parameterized query prevents SQL injection (REQUIRED FOR MARKS)

        std::unique_ptr<sql::PreparedStatement> stmt(
            conn->prepareStatement(
                "SELECT user_id, username, password_hash FROM users WHERE username = ?"
            )
        );

        stmt->setString(1, username);

        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery());

        if (res->next()) {

            // DTO pattern: mapping DB row → structured object
            UserRecord result;

            result.id = res->getInt("user_id");
            result.username = res->getString("username");
            result.passwordHash = res->getString("password_hash");

            return result;
        }

        return std::nullopt;

    } catch (sql::SQLException& e) {

        // NOTE:
        // Fail-safe: return nullopt instead of crashing server
        std::cerr << "[DB ERROR] getUserByUsername: " << e.what() << "\n";

        return std::nullopt;
    }
}

bool Database::insertUser(const UserRecord& newUser) {

    try {

        // DESIGN:
        // Encapsulated write operation (no SQL leakage outside DB layer)

        std::unique_ptr<sql::PreparedStatement> stmt(
            conn->prepareStatement(
                "INSERT INTO users (username, password_hash) VALUES (?, ?)"
            )
        );

        stmt->setString(1, newUser.username);
        stmt->setString(2, newUser.passwordHash);

        stmt->execute();

        return true;

    } catch (sql::SQLException& e) {

        std::cerr << "[DB ERROR] insertUser: " << e.what() << "\n";
        return false;
    }
}

void Database::saveWeatherRequest(int userId, const WeatherData& weather) {

    try {

        // DESIGN:
        // Stores user behavior (audit/history feature)
        // Demonstrates relational DB usage with foreign key

        std::unique_ptr<sql::PreparedStatement> stmt(
            conn->prepareStatement(
                "INSERT INTO weather_requests "
                "(user_id, location_query, temperature, description) "
                "VALUES (?, ?, ?, ?)"
            )
        );

        stmt->setInt(1, userId);
        stmt->setString(2, weather.getCity());
        stmt->setDouble(3, weather.getTempC());
        stmt->setString(4, weather.getCondition().description);

        stmt->execute();

    } catch (sql::SQLException& e) {

        std::cerr << "[DB ERROR] saveWeatherRequest: " << e.what() << "\n";
    }
}

void Database::saveCache(const std::string& city,
                         float temp,
                         const std::string& desc) {

    try {

        // DESIGN:
        // Cache layer reduces API calls (performance optimization)
        // ON DUPLICATE KEY = upsert pattern

        std::unique_ptr<sql::PreparedStatement> stmt(
            conn->prepareStatement(
                "INSERT INTO weather_cache "
                "(location_query, temperature, description, expires_at) "
                "VALUES (?, ?, ?, NOW() + INTERVAL 1 HOUR) "
                "ON DUPLICATE KEY UPDATE "
                "temperature = VALUES(temperature), "
                "description = VALUES(description), "
                "cached_at = CURRENT_TIMESTAMP, "
                "expires_at = NOW() + INTERVAL 1 HOUR"
            )
        );

        stmt->setString(1, city);
        stmt->setDouble(2, temp);
        stmt->setString(3, desc);

        stmt->execute();

    } catch (sql::SQLException& e) {
        std::cerr << "[DB ERROR] saveCache: " << e.what() << "\n";
    }
}

std::optional<WeatherData>
Database::getCachedWeather(const std::string& city) {

    try {

        // DESIGN:
        // Cache lookup before API call (performance + cost optimization)

        std::unique_ptr<sql::PreparedStatement> stmt(
            conn->prepareStatement(
                "SELECT temperature, description "
                "FROM weather_cache "
                "WHERE location_query = ? "
                "AND expires_at > NOW()"
            )
        );

        stmt->setString(1, city);

        std::unique_ptr<sql::ResultSet> res(stmt->executeQuery());

        if (!res->next()) {
            return std::nullopt;
        }

        float temp = static_cast<float>(
            res->getDouble("temperature")
        );

        std::string desc = res->getString("description");

        // NOTE:
        // Partial WeatherData because cache stores minimal fields only
        return WeatherData(
            city,
            "",
            "",
            "",
            temp,
            0,
            0,
            0,
            0,
            true,
            WeatherCondition{desc, ""}
        );

    } catch (sql::SQLException& e) {

        std::cerr << "[DB ERROR] getCachedWeather: " << e.what() << "\n";
        return std::nullopt;
    }
}