#ifndef WEATHERDTO_HPP
#define WEATHERDTO_HPP

#include <string>

// Raw data extracted from WeatherAPI JSON
// Used ONLY inside WeatherClient for parsing
struct WeatherDTO {

    // Location
    std::string city;
    std::string country;
    std::string region;

    // Weather metrics
    float tempC;
    float windKph;
    float precipMm;

    int humidity;
    int cloud;
    bool is_day;

    // Condition
    std::string condition_text;
    std::string condition_icon;
    std::string windDir;
};
#endif
