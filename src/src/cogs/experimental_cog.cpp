#include "cogs/experimental_cog.h"

#include "interaction_utils.h"
#include "util/morse.h"

std::string_view Experimental::name() const {
    return "Experimental";
}

std::vector<CogCommand> Experimental::commands(dpp::snowflake application_id) const {
    dpp::slashcommand cmd("morseify", "Reply with Morse code for the given text", application_id);
    cmd.add_option(dpp::command_option(dpp::co_string, "text", "Text to encode", true));
    return {{cmd, morseify}};
}

void Experimental::morseify(const dpp::slashcommand_t& event) {
    const auto text = get_string_parameter(event, "text");
    if (!text) {
        reply_ephemeral(event, "Missing **text** option.");
        return;
    }

    const std::string reply = format_morseify_reply(*text);
    if (reply.empty()) {
        reply_text(event, "No encodable characters in that text.");
        return;
    }
    reply_text(event, reply);
}
