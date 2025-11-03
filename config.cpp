#include "config.h"

#include <cctype>
#include <stdexcept>
#include <string>

void Config::Load(std::string_view text)
{
    data_.clear();
    std::size_t start = 0;
    while (start < text.size()) {
        auto end = text.find('\n', start);
        if (end == std::string_view::npos) {
            end = text.size();
        }

        std::string_view line = text.substr(start, end - start);

        // Strip trailing '\r' (CRLF)
        if (!line.empty() && line.back() == '\r') {
            line.remove_suffix(1);
        }

        // Skip comments/empty; accept "key=value"
        if (!line.empty() && line[0] != '#') {
            auto eq = line.find('=');
            if (eq != std::string_view::npos) {
                auto key = Trim(line.substr(0, eq));
                auto val = Trim(line.substr(eq + 1));
                
                data_[key] = val;
            }
        }

        start = end + 1;
    }
}

std::optional<std::string_view> Config::Get(std::string_view key) const
{
    const auto it = data_.find(key);
    if (it == data_.end()) {
        return std::nullopt;
    }
    return it->second;
}

std::optional<std::uint16_t> Config::GetU16(std::string_view key) const
{
    const auto val = Get(key);
    if (!val) {
        return std::nullopt;
    }

    try {
        const int x = std::stoi(std::string(*val));
        return static_cast<std::uint16_t>(x);
    } catch (...) {
        return std::nullopt;
    }
}

std::optional<bool> Config::GetBool(std::string_view key) const
{
    const auto val = Get(key);
    if (!val) {
        return std::nullopt;
    }

    auto s = Trim(*val);

    const auto LowerEq = [](std::string_view a, std::string_view b) {
        if (a.size() != b.size()) {
            return false;
        }
        for (std::size_t i = 0; i < a.size(); ++i) {
            const char ca = static_cast<char>(std::tolower(a[i]));
            const char cb = static_cast<char>(std::tolower(b[i]));
            if (ca != cb) {
                return false;
            }
        }
        return true;
    };

    if (LowerEq(s, "true"))  return true;
    if (LowerEq(s, "false")) return false;
    return std::nullopt;
}

std::string_view Config::Trim(std::string_view sv)
{
    std::size_t i = 0;
    std::size_t j = sv.size();

    while (i < j && std::isspace(static_cast<unsigned char>(sv[i]))) { ++i; }
    while (j > i && std::isspace(static_cast<unsigned char>(sv[j - 1]))) { --j; }

    return sv.substr(i, j - i);
}
