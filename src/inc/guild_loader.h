#pragma once

#include <dpp/dpp.h>
#include <optional>

// Dev guild ID for --dev mode (artifacts/guild_id.txt, one line, numeric snowflake).
std::optional<dpp::snowflake> load_dev_guild_id();
