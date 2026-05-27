#include "interaction_utils.h"

#include <spdlog/spdlog.h>

std::optional<std::string> get_string_parameter(const dpp::slashcommand_t& event,
                                                const std::string& name) {
    const dpp::command_value value = event.get_parameter(name);
    if (!std::holds_alternative<std::string>(value)) {
        return std::nullopt;
    }
    return std::get<std::string>(value);
}

void reply_text(const dpp::slashcommand_t& event, const std::string& content) {
    event.reply(content, [](const dpp::confirmation_callback_t& callback) {
        if (callback.is_error()) {
            spdlog::error("Discord reply failed: {}", callback.get_error().human_readable);
        }
    });
}

void reply_ephemeral(const dpp::slashcommand_t& event, const std::string& content) {
    dpp::message message;
    message.set_content(content);
    message.flags = dpp::m_ephemeral;
    event.reply(message, [](const dpp::confirmation_callback_t& callback) {
        if (callback.is_error()) {
            spdlog::error("Discord ephemeral reply failed: {}",
                callback.get_error().human_readable);
        }
    });
}
