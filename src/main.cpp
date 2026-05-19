#include "auth/AuthService.hpp"
#include "database/Database.hpp"
#include "service/WeatherService.hpp"
#include "service/Argon2PasswordHasher.hpp"
#include "client/WeatherClient.hpp"
#include "utils/HttpClient.hpp"
#include "interface/IJwtService.hpp"
#include "config/Config.hpp"
#include "server/HttpServer.hpp"
#include <thread>
#include <chrono>

#include <iostream>

#include "service/JwtService.hpp"


// ========================================
// Infrastructure layer
// ========================================
// Database connection
// Password hashing
// JWT authentication

// ========================================
// External services
// ========================================
// HTTP client
// Weather API client

// ========================================
// Business services
// ========================================
// Authentication logic
// Weather logic + caching

// ========================================
// HTTP API server
// ========================================





int main() {
    std::cout.setf(std::ios::unitbuf);

    std::cout << "[CONFIG] Environment loaded\n";
    Database db(
        Config::Database::host(),
        Config::Database::user(),
        Config::Database::password(),
        Config::Database::name()
    );

    bool connected = false;

    for (int attempt = 1; attempt <= 10; ++attempt) {

        std::cout
            << "[DB] Connection attempt "
            << attempt
            << "/10\n";

        if (db.connect()) {

            connected = true;

            std::cout<< "[DB] Connected successfully\n";

            break;
        }

        std::this_thread::sleep_for(
            std::chrono::seconds(3)
        );

    }

    if (!connected) {

        std::cerr<< "[FATAL] Could not connect to database\n";
        return 1;

    }






    Argon2PasswordHasher hasher;
    JwtService jwt;

    AuthService auth(db, hasher, jwt);

    HttpClient http;
    WeatherClient weatherClient(http);
    WeatherService weatherService(weatherClient, db);

    HttpServer server(
        auth,
        weatherService,
        jwt
    );

    server.start(8080);

    return 0;
}