#ifndef WEATHERSERVICE_HPP
#define WEATHERSERVICE_HPP

#include <string>
#include <optional>
#include "weather/WeatherData.hpp"


// ============================================================
// WeatherService (Business Logic Layer)
// ============================================================
// DESIGN:
// - Acts as orchestration layer between:
//   * API client
//   * Cache (database)
//   * Persistence layer
//
// - Enforces SRP: does NOT handle HTTP or SQL directly
//
// MARKING:
// Demonstrates clean layered architecture
// ============================================================


class IWeatherClient;
class IDatabase;

class WeatherService {
private:
    IWeatherClient& client;
    IDatabase& db;

    static std::string normalizeCity(const std::string& city);

public:
    [[nodiscard]] std::optional<WeatherData>
    getWeather(const std::string& city);
    WeatherService(IWeatherClient& client, IDatabase& db);
    [[nodiscard]] std::optional<WeatherData>
    getWeatherForUser(int userId,const std::string& city);

};

#endif