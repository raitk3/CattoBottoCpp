#pragma once

#include "cogs/cog.h"

class Chat : public Cog {
public:
    std::string_view name() const override;
    std::vector<CogCommand> commands(dpp::snowflake application_id) const override;

private:
    static void commandify(const dpp::slashcommand_t& event);
};
