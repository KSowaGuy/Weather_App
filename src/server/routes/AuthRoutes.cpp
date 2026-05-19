#include "AuthRoutes.hpp"

#include <iostream>
#include <nlohmann/json.hpp>

#include "auth/AuthService.hpp"
#include "middleware/RateLimiter.hpp"
#include "utils/ApiResponse.hpp"
#include "utils/JsonUtils.hpp"
#include "utils/Validation.hpp"

// DESIGN:
// REST Controller Layer
// - Handles HTTP only
// - Validates input
// - Delegates business logic to AuthService

// SECURITY NOTE:
// Generic error messages prevent credential enumeration attacks


using json = nlohmann::json;

void registerAuthRoutes(
    httplib::Server& server,
    AuthService& authService,
    RateLimiter& limiter
) {

    server.Post(
        "/register",
        [&](const httplib::Request& req,
            httplib::Response& res) {

        try {

            auto body = json::parse(req.body);

            // REQUIRED FIELDS
            if (!hasFields(body, {"username", "password"})) {

                ApiResponse::error(
                    res,
                    400,
                    "missing fields"
                );

                return;
            }

            std::string username = body["username"];
            std::string password = body["password"];

            // USERNAME VALIDATION
            if (!isValidUsername(username)) {

                ApiResponse::error(
                    res,
                    400,
                    "invalid username"
                );

                return;
            }

            // PASSWORD VALIDATION
            if (!isValidPassword(password)) {

                ApiResponse::error(
                    res,
                    400,
                    "invalid password"
                );

                return;
            }

            auto result =
                authService.registerUser(
                    username,
                    password
                );

            switch (result) {

                case RegisterResult::Success:

                    ApiResponse::success(
                        res,
                        201,
                        {
                            {"message", "user created"}
                        }
                    );

                    break;

                case RegisterResult::AlreadyExists:

                    ApiResponse::error(
                        res,
                        409,
                        "user exists"
                    );

                    break;

                default:

                    ApiResponse::error(
                        res,
                        500,
                        "registration failed"
                    );
            }

        } catch (const std::exception& e) {

            std::cerr
                << "[REGISTER ERROR] "
                << e.what()
                << "\n";

            ApiResponse::error(
                res,
                400,
                "invalid json"
            );
        }
    });

    server.Post(
        "/login",
        [&](const httplib::Request& req,
            httplib::Response& res) {

        try {

            std::string ip = req.remote_addr;

            // RATE LIMIT CHECK
            if (limiter.isBlocked(ip)) {

                ApiResponse::error(
                    res,
                    429,
                    "too many attempts"
                );

                return;
            }

            auto body = json::parse(req.body);

            // REQUIRED FIELDS
            if (!hasFields(body, {"username", "password"})) {

                ApiResponse::error(
                    res,
                    400,
                    "missing fields"
                );

                return;
            }

            std::string username = body["username"];
            std::string password = body["password"];

            // USERNAME VALIDATION
            if (!isValidUsername(username)) {

                ApiResponse::error(
                    res,
                    400,
                    "invalid username"
                );

                return;
            }

            auto login =
                authService.login(
                    username,
                    password
                );

            // LOGIN FAILED
            // Do not reveal whether username or password was incorrect
            if (!login) {

                limiter.recordFailure(ip);

                ApiResponse::error(
                    res,
                    401,
                    "invalid credentials"
                );

                return;
            }

            // LOGIN SUCCESS
            limiter.reset(ip);

            ApiResponse::success(
                res,
                200,
                {
                    {"token", login->token}
                }
            );

        } catch (const std::exception& e) {

            std::cerr
                << "[LOGIN ERROR] "
                << e.what()
                << "\n";

            ApiResponse::error(
                res,
                400,
                "invalid json"
            );
        }
    });
}