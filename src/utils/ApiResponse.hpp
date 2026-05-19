#ifndef API_RESPONSE_HPP
#define API_RESPONSE_HPP

#include <httplib.h>
#include <nlohmann/json.hpp>

namespace ApiResponse {

    inline void success(
        httplib::Response& res,
        int status,
        const nlohmann::json& data
    ) {

        res.status = status;

        res.set_content(
            data.dump(),
            "application/json"
        );
    }

    inline void error(
        httplib::Response& res,
        int status,
        const std::string& message
    ) {

        res.status = status;

        res.set_content(
            nlohmann::json{
                {"error", message}
            }.dump(),
            "application/json"
        );
    }
}

#endif
