#include "cogs/chat_cog.h"

#include <cctype>
#include <sstream>
#include <string_view>

#include "interaction_utils.h"

namespace {

std::string commandify_text(std::string_view text) {
    std::ostringstream out;
    bool first = true;

    for (size_t i = 0; i < text.size();) {
        const size_t start = i;
        while (i < text.size() && text[i] != ',') {
            ++i;
        }

        size_t seg_start = start;
        const size_t seg_end = i;
        while (seg_start < seg_end && std::isspace(static_cast<unsigned char>(text[seg_start]))) {
            ++seg_start;
        }
        size_t seg_stop = seg_end;
        while (seg_stop > seg_start && std::isspace(static_cast<unsigned char>(text[seg_stop - 1]))) {
            --seg_stop;
        }

        if (seg_start < seg_stop) {
            if (!first) {
                out << ',';
            }
            first = false;
            out << '`' << text.substr(seg_start, seg_stop - seg_start) << '`';
        }

        if (i < text.size() && text[i] == ',') {
            ++i;  // skip delimiter before next segment
        }
    }

    return out.str();
}

}  // namespace

std::string_view Chat::name() const {
    return "Chat";
}

std::vector<CogCommand> Chat::commands(dpp::snowflake application_id) const {
    dpp::slashcommand cmd("commandify", "Wrap comma-separated words in backticks", application_id);
    cmd.add_option(dpp::command_option(dpp::co_string, "text", "Comma-separated words", true));
    return {{cmd, commandify}};
}

void Chat::commandify(const dpp::slashcommand_t& event) {
    const auto text = get_string_parameter(event, "text");
    if (!text) {
        reply_ephemeral(
            event,
            "Missing **text** option. Restart the bot (`--dev`) so slash commands refresh, then try again.");
        return;
    }

    const std::string reply = commandify_text(*text);
    if (reply.empty()) {
        reply_text(event, "No words to commandify. Use comma-separated text, e.g. `aa, bb, cc`.");
        return;
    }
    reply_text(event, reply);
}
