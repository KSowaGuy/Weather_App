#include "WeatherClient.hpp"
#include "utils/HttpClient.hpp"
#include "config/Config.hpp"
#include <nlohmann/json.hpp>
#include <iostream>
using json = nlohmann::json;

WeatherClient::WeatherClient(HttpClient& httpClient)
        : http(httpClient) {}

WeatherDTO WeatherClient::parseToDTO(
const std::string& jsonStr
) {

    auto j = json::parse(jsonStr);

    WeatherDTO dto;

    try {

        const auto& location =
            j.at("location");

        const auto& current =
            j.at("current");

        const auto& condition =
            current.at("condition");

        dto.city =
            location.at("name").get<std::string>();

        dto.country =
            location.at("country").get<std::string>();

        dto.region =
            location.at("region").get<std::string>();

        dto.tempC =
            current.at("temp_c").get<float>();

        dto.windKph =
            current.at("wind_kph").get<float>();

        dto.precipMm =
            current.at("precip_mm").get<float>();

        dto.humidity =
            current.at("humidity").get<int>();

        dto.cloud =
            current.at("cloud").get<int>();

        dto.is_day =
            current.at("is_day").get<int>() == 1;

        dto.condition_text =
            condition.at("text").get<std::string>();

        dto.condition_icon =
            condition.at("icon").get<std::string>();

        dto.windDir =
            current.at("wind_dir").get<std::string>();

    } catch (const std::exception& e) {

        throw std::runtime_error(
            std::string("Weather JSON parse failure: ")
            + e.what()
        );
    }

    return dto;

}

WeatherData WeatherClient::toDomain(const WeatherDTO& dto) {
    return WeatherData(
        dto.city,
        dto.country,
        dto.region,
        dto.windDir,
        dto.tempC,
        dto.windKph,
        dto.precipMm,
        dto.humidity,
        dto.cloud,
        dto.is_day,
        WeatherCondition{dto.condition_text, dto.condition_icon}
    );
}

std::optional<WeatherData> WeatherClient::fetchWeather(const std::string& city) {

    std::string host = "api.weatherapi.com";

    std::string path =
        "/v1/current.json?key=" +
        Config::Weather::apiKey() +
        "&q=" + city;
    auto response = http.get(host, path);

    if (!response) {
        std::cerr << "[HTTP ERROR] No response received\n";
        return std::nullopt;
    }

    try {
        WeatherDTO dto = parseToDTO(*response);
        return toDomain(dto);

    } catch (const std::exception& e) {
        std::cerr << "[JSON ERROR] " << e.what() << "\n";
        return std::nullopt;
    }
}