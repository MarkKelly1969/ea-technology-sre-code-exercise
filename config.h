#pragma once
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <unordered_map>

class Config {
public:
    void Load(std::string_view text);

    std::optional<std::string_view> Get(std::string_view key) const;
    std::optional<std::uint16_t> GetU16(std::string_view key) const;
    std::optional<bool> GetBool(std::string_view key) const;

private:
    static std::string_view Trim(std::string_view sv);

    // BUG (lifetime): holds views into caller buffer
    std::unordered_map<std::string_view, std::string_view> data_;
};
