#ifndef I_WEATHERCLIENT_HPP
#define I_WEATHERCLIENT_HPP

#include <string>
#include <optional>
#include "weather/WeatherData.hpp"

class IWeatherClient {
public:
    virtual ~IWeatherClient() = default;

    virtual std::optional<WeatherData>
    fetchWeather(const std::string& city) = 0;
};

#endif