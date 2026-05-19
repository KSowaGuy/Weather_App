#ifndef RESPONSE_UTILS_HPP
#define RESPONSE_UTILS_HPP

#include <httplib.h>
#include <nlohmann/json.hpp>

inline void jsonResponse(
    httplib::Response& res,
    int status,
    const nlohmann::json& body
) {

    res.status = status;

    res.set_content(
        body.dump(),
        "application/json"
    );
}

#endif
