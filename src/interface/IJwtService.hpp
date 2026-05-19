#ifndef I_JWT_SERVICE_HPP
#define I_JWT_SERVICE_HPP

#include <string>
#include <optional>

class IJwtService {
public:
    virtual ~IJwtService() = default;

    virtual std::string generateToken(int userId) = 0;
    virtual std::optional<int> verifyToken(const std::string& token) = 0;
};

#endif