#ifndef JWT_SERVICE_HPP
#define JWT_SERVICE_HPP

#include "interface/IJwtService.hpp"
#include <string>
#include <optional>

class JwtService : public IJwtService {
public:
    ~JwtService() override = default;

    std::string generateToken(int userId) override;
    std::optional<int> verifyToken(const std::string& token) override;
};

#endif