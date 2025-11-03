#define CATCH_CONFIG_MAIN
#include <catch2/catch_test_macros.hpp>
#include "config.h"

using namespace std::string_view_literals;

TEST_CASE("Loads key=value and trims whitespace")
{
    Config cfg;
    cfg.Load("port = 8080\nflag=true\n#comment\nname= device\r\n");

    REQUIRE(cfg.Get("port").has_value());
    REQUIRE(*cfg.Get("port") == "8080"sv);

    REQUIRE(cfg.GetBool("flag").has_value());
    REQUIRE(*cfg.GetBool("flag") == true);

    REQUIRE(cfg.Get("name").has_value());
    REQUIRE(*cfg.Get("name") == "device"sv);
}

TEST_CASE("GetU16 rejects negatives and out-of-range")
{
    Config cfg;
    cfg.Load("ok=65535\nneg=-1\nbig=70000\n");

    REQUIRE(cfg.GetU16("ok").has_value());
    REQUIRE(*cfg.GetU16("ok") == 65535);

    // Fails with current narrowing bug
    REQUIRE_FALSE(cfg.GetU16("neg").has_value());
    REQUIRE_FALSE(cfg.GetU16("big").has_value());
}

TEST_CASE("Lifetime: temporary buffer must still be safe")
{
    Config cfg;
    cfg.Load(std::string{"key=val\n"}); // temporary destroyed after call

    // UB with current string_view storage
    REQUIRE(cfg.Get("key").has_value());
    REQUIRE(*cfg.Get("key") == "val");
}
