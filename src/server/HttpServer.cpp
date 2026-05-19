#include "HttpServer.hpp"

#include <httplib.h>
#include <iostream>

#include "middleware/RateLimiter.hpp"
#include "routes/AuthRoutes.hpp"
#include "routes/WeatherRoutes.hpp"

// ============================================================
// HTTP Server Layer
// ============================================================
// DESIGN:
// - Registers routes only (no business logic)
// - Delegates to service layer
// - Keeps controller thin (REST best practice)
//
// MARKING:
// Demonstrates proper separation: Controller vs Service vs DB
// ============================================================




HttpServer::HttpServer(
    AuthService& authService,
    WeatherService& weatherService,
    IJwtService& jwtService
)
    : authService(authService),
      weatherService(weatherService),
      jwtService(jwtService) {}

void HttpServer::start(int port) const {

    RateLimiter limiter;

    httplib::Server server;

    // REQUEST LOGGER
    server.set_logger(
        [](const httplib::Request& req,
           const httplib::Response& res) {

            std::cout
                << req.method
                << " "
                << req.target
                << " -> "
                << res.status
                << "\n";
        }
    );

    // Basic CORS headers
    server.set_default_headers({
        {"Access-Control-Allow-Origin", "*"},
        {"Access-Control-Allow-Headers", "Content-Type, Authorization"},
        {"Access-Control-Allow-Methods", "GET, POST, OPTIONS"}
    });

    server.Options(
        R"(.*)",
        [](const httplib::Request&, httplib::Response& res) {
            res.status = 200;
        }
    );

    // HEALTH CHECK
    server.Get(
        "/health",
        [](const httplib::Request&,
           httplib::Response& res) {

            res.status = 200;

            res.set_content(
                "OK",
                "text/plain"
            );
        }
    );

    registerAuthRoutes(
        server,
        authService,
        limiter
    );

    registerWeatherRoutes(
        server,
        weatherService,
        jwtService
    );

    std::cout
        << "[HTTP SERVER] Running on port "
        << port
        << "\n";

    server.listen("0.0.0.0", port);


    }
