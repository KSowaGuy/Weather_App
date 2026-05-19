#ifndef WEATHERDATA_HPP
#define WEATHERDATA_HPP

#include <string>



struct WeatherCondition {
    //std::string text;
    std::string description;
    std::string icon;
};

class WeatherData {
private:
    std::string city;
    std::string country;
    //country_name
    std::string region;
    std::string windDir;

    float tempC;
    //temp_f
    float windKph;
    //wind_mph
    float precipMm;
    //,precip_in,

    int humidity;
    int cloud;

    bool isDay;

    WeatherCondition condition;
    //gust_mph,gust_kph
    //pressure_mb,pressure_in,


public:
    WeatherData(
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
    );

    [[nodiscard]] const std::string& getCity() const;
    [[nodiscard]] const std::string& getCountry() const;
    [[nodiscard]] const std::string& getRegion() const;
    [[nodiscard]] const std::string& getWindDir() const;

    [[nodiscard]] float getTempC() const;
    [[nodiscard]] float getWindKph() const;
    [[nodiscard]] float getPrecipMm() const;

    [[nodiscard]] int getHumidity() const;
    [[nodiscard]] int getCloud() const;
    [[nodiscard]] bool getIsDay() const;

    [[nodiscard]] const WeatherCondition& getCondition() const;
};


#endif