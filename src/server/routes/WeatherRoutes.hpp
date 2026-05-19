#ifndef WEATHER_ROUTES_HPP
#define WEATHER_ROUTES_HPP

#include <httplib.h>

class WeatherService;
class IJwtService;

void registerWeatherRoutes(
    httplib::Server& server,
    WeatherService& weatherService,
    IJwtService& jwtService
);

#endif
