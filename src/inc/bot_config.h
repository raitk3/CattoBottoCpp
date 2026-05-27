#pragma once

#include <dpp/dpp.h>

struct BotConfig {
    bool dev_mode = false;
    dpp::snowflake dev_guild_id = 0;
};

bool parse_command_line(int argc, char** argv, BotConfig& config);
