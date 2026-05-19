#include "WeatherRoutes.hpp"

#include "middleware/AuthMiddleware.hpp"
#include "service/WeatherService.hpp"
#include "utils/ApiResponse.hpp"
#include "utils/Validation.hpp"

// DESIGN:
// Protected endpoint requiring JWT authentication
// Demonstrates secure API design (Phase 3 requirement)






void registerWeatherRoutes(
    httplib::Server& server,
    WeatherService& weatherService,
    IJwtService& jwtService
) {

    server.Get(
        "/weather",
        [&](const httplib::Request& req,
            httplib::Response& res) {

        auto userId =
            authenticateRequest(
                req,
                jwtService
            );

        if (!userId) {

            ApiResponse::error(
                res,
                401,
                "unauthorized"
            );

            return;
        }

        if (!req.has_param("city")) {

            ApiResponse::error(
                res,
                400,
                "missing city parameter"
            );

            return;
        }

        std::string city =
            req.get_param_value("city");

        // VALIDATION
        if (!isValidCity(city)) {

            ApiResponse::error(
                res,
                400,
                "invalid city"
            );

            return;
        }

        auto weather =
            weatherService.getWeatherForUser(
                *userId,
                city
            );

        if (!weather) {

            ApiResponse::error(
                res,
                404,
                "weather not found"
            );

            return;
        }

        ApiResponse::success(
            res,
            200,
            {
                {"city", weather->getCity()},
                {"temperature", weather->getTempC()},
                {
                    "description",
                    weather->getCondition().description
                }
            }
        );
    });
}