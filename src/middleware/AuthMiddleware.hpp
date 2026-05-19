#ifndef AUTH_MIDDLEWARE_HPP
#define AUTH_MIDDLEWARE_HPP

#include <optional>

namespace httplib {
    struct Request;
}

class IJwtService;

std::optional<int> authenticateRequest(
    const httplib::Request& req,
    IJwtService& jwt
);

#endif
