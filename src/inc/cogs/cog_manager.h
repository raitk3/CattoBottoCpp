#pragma once

#include <dpp/dpp.h>
#include <memory>
#include <string>
#include <string_view>
#include <utility>
#include <vector>

#include "bot_config.h"
#include "cogs/cog.h"

class CogManager {
public:
    explicit CogManager(BotConfig config);

    template <typename TCog, typename... TArgs>
    void add_cog(TArgs&&... args) {
        cogs_.push_back(std::make_unique<TCog>(std::forward<TArgs>(args)...));
    }

    std::vector<dpp::slashcommand> all_commands(dpp::snowflake application_id) const;
    bool dispatch(const dpp::slashcommand_t& event) const;
    void register_commands(dpp::cluster& bot) const;

private:
    CogCommand help_command(dpp::snowflake application_id) const;
    std::string build_help_text(dpp::snowflake application_id) const;
    std::string build_category_help_text(dpp::snowflake application_id,
                                         std::string_view category) const;
    bool dispatch_command(const CogCommand& command, const dpp::slashcommand_t& event) const;

    BotConfig config_;
    std::vector<std::unique_ptr<Cog>> cogs_;
};
