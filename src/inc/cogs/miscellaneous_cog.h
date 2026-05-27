#pragma once

#include "cogs/cog.h"

class Miscellaneous : public Cog {
public:
    std::string_view name() const override;
    std::vector<CogCommand> commands(dpp::snowflake application_id) const override;

private:
    static void mark_error(const dpp::slashcommand_t& event);
};
