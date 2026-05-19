#include "HttpClient.hpp"
#include "config/Config.hpp"
#include <httplib.h>
#include <iostream>

std::optional<std::string> HttpClient::get(
    const std::string& host,
    const std::string& path
) {
    // REAL HTTP
    httplib::SSLClient cli(host);

    cli.enable_server_certificate_verification(true);
    cli.set_follow_location(true);

    cli.set_connection_timeout(Config::Http::TIMEOUT_SECONDS);

    cli.set_read_timeout(Config::Http::TIMEOUT_SECONDS);

    httplib::Headers headers = {
        { "User-Agent", "WeatherApp/1.0" }
    };

    auto res = cli.Get(path, headers);

    if (!res) {
        std::cerr << "[HTTP CLIENT ERROR] Request failed\n";
        return std::nullopt;
    }

    std::cout << "[HTTP STATUS] " << res->status << "\n";

    if (res->status != 200) {
        std::cout << "[HTTP BODY]\n" << res->body << "\n";
        return std::nullopt;
    }

    return res->body;
}
