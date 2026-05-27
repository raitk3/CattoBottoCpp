#pragma once

#include <dpp/dpp.h>
#include <optional>
#include <string>

std::optional<std::string> get_string_parameter(const dpp::slashcommand_t& event,
                                                const std::string& name);

void reply_text(const dpp::slashcommand_t& event, const std::string& content);
void reply_ephemeral(const dpp::slashcommand_t& event, const std::string& content);
