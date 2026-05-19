#ifndef JSON_UTILS_HPP
#define JSON_UTILS_HPP

#include <nlohmann/json.hpp>
#include <ranges>
#include <vector>

inline bool hasFields(
    const nlohmann::json& j,
    const std::vector<std::string>& fields
) {

    return std::ranges::all_of(
        fields,
        [&](const auto& field) {
            return j.contains(field);
        }
    );
}

#endif