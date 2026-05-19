#ifndef HTTPCLIENT_HPP
#define HTTPCLIENT_HPP

#include <string>
#include <optional>

class HttpClient {
public:
    std::optional<std::string> get(const std::string& host,const std::string& path);
};
#endif