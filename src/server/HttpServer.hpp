#ifndef HTTP_SERVER_HPP
#define HTTP_SERVER_HPP

#include "auth/AuthService.hpp"
#include "service/WeatherService.hpp"
#include "interface/IJwtService.hpp"

class HttpServer {
private:
    AuthService& authService;
    WeatherService& weatherService;
    IJwtService& jwtService;

public:
    HttpServer(
        AuthService& authService,
        WeatherService& weatherService,
        IJwtService& jwtService
    );

    void start(int port) const;
};

#endif
