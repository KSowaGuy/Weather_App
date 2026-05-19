#include "WeatherService.hpp"

#include <algorithm>
#include <ranges>
#include <cctype>
#include <iostream>

#include "interface/IWeatherClient.hpp"
#include "interface/IDatabase.hpp"


// DESIGN:
// Normalizes input to improve cache hit rate consistency

// CACHE STRATEGY:
// 1. Check DB cache first
// 2. If miss → call external API
// 3. Store result in cache

// NOTE:
// This reduces external API usage and improves performance

WeatherService::WeatherService(
    IWeatherClient& client,
    IDatabase& db
)
    : client(client),
      db(db) {}

std::string WeatherService::normalizeCity(
    const std::string& city
) {

    std::string result = city;

    std::ranges::transform(
        result,
        result.begin(),
        [](unsigned char c) {

            return static_cast<char>(
                std::tolower(c)
            );
        }
    );

    return result;
}

std::optional<WeatherData>
WeatherService::getWeather(
    const std::string& city
) {

    std::string normalized =
        normalizeCity(city);

    if (auto cached =
        db.getCachedWeather(normalized)) {

        std::cout
            << "[CACHE HIT] "
            << normalized
            << "\n";

        return cached;
        }

    std::cout
        << "[CACHE MISS] "
        << normalized
        << "\n";

    auto weather =
        client.fetchWeather(normalized);

    if (!weather) {
        return std::nullopt;
    }

    db.saveCache(
        normalized,
        weather->getTempC(),
        weather->getCondition().description
    );

    return weather;
}

std::optional<WeatherData>
WeatherService::getWeatherForUser(
    int userId,
    const std::string& city
) {

    auto weather =
        getWeather(city);

    if (!weather) {
        return std::nullopt;
    }

    db.saveWeatherRequest(
        userId,
        *weather
    );

    return weather;
}