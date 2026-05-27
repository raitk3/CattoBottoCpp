#include "cogs/miscellaneous_cog.h"

#include <spdlog/spdlog.h>

#include "interaction_utils.h"

std::string_view Miscellaneous::name() const {
    return "Miscellaneous";
}

std::vector<CogCommand> Miscellaneous::commands(dpp::snowflake application_id) const {
    dpp::slashcommand cmd("mark_error", "Mark an error of this bot in logs", application_id);
    cmd.add_option(dpp::command_option(dpp::co_string, "text", "Error message to log", true));
    return {{cmd, mark_error}};
}

void Miscellaneous::mark_error(const dpp::slashcommand_t& event) {
    const auto text = get_string_parameter(event, "text");
    if (!text) {
        reply_ephemeral(event, "Missing **text** option.");
        return;
    }

    spdlog::error("{}", *text);
    reply_ephemeral(event, "Error has been logged.");
}
