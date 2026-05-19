#ifndef AUTH_ROUTES_HPP
#define AUTH_ROUTES_HPP

#include <httplib.h>

class AuthService;
class RateLimiter;

void registerAuthRoutes(
    httplib::Server& server,
    AuthService& authService,
    RateLimiter& limiter
);

#endif