#ifndef WEATHERCLIENT_HPP
#define WEATHERCLIENT_HPP

#include <string>
#include <optional>

#include "weather/WeatherDTO.hpp"
#include "weather/WeatherData.hpp"
#include "interface/IWeatherClient.hpp"


class HttpClient;

class WeatherClient : public IWeatherClient {
private:
    HttpClient& http;

    // Step 1: JSON → DTO (raw parsing only)
    static WeatherDTO parseToDTO(const std::string& json);

    // Step 2: DTO → Domain model
    static WeatherData toDomain(const WeatherDTO& dto);

public:
    explicit WeatherClient(HttpClient& httpClient);

    // Public API: clean and simple
    std::optional<WeatherData> fetchWeather(const std::string& city) override;
};

#endif
