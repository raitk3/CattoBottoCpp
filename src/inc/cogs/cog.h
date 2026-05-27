#pragma once

#include <dpp/dpp.h>
#include <functional>
#include <string_view>
#include <vector>

struct CogCommand {
    dpp::slashcommand command;
    std::function<void(const dpp::slashcommand_t&)> handler;
};

// Base class for discord.py-style cogs: each cog registers slash commands and handles them.
class Cog {
public:
    virtual ~Cog() = default;

    virtual std::string_view name() const = 0;
    virtual std::vector<CogCommand> commands(dpp::snowflake application_id) const = 0;
};
