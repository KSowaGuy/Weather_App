#include "WeatherData.hpp"

#include <utility>

// constructor
WeatherData::WeatherData(
    std::string  city,
    std::string  country,
    std::string  region,
    std::string  windDir,
    float tempC,
    float windKph,
    float precipMm,
    int humidity,
    int cloud,
    bool isDay,
    WeatherCondition  condition
)
    : city(std::move(city)),
      country(std::move(country)),
      region(std::move(region)),
      windDir(std::move(windDir)),
      tempC(tempC),
      windKph(windKph),
      precipMm(precipMm),
      humidity(humidity),
      cloud(cloud),
      isDay(isDay),
      condition(std::move(condition))
{}

// getters
const std::string& WeatherData::getCity() const {
    return city;
}

const std::string& WeatherData::getCountry() const {
    return country;
}

const std::string& WeatherData::getRegion() const {
    return region;
}

const std::string& WeatherData::getWindDir() const {
    return windDir;
}

float WeatherData::getTempC() const {
    return tempC;
}

float WeatherData::getWindKph() const {
    return windKph;
}

float WeatherData::getPrecipMm() const {
    return precipMm;
}

int WeatherData::getHumidity() const {
    return humidity;
}

int WeatherData::getCloud() const {
    return cloud;
}

bool WeatherData::getIsDay() const {
    return isDay;
}

const WeatherCondition& WeatherData::getCondition() const {
    return condition;
}