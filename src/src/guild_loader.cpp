#include "guild_loader.h"

#include "artifact_loader.h"

#include <stdexcept>

std::optional<dpp::snowflake> load_dev_guild_id() {
    const auto raw = load_artifact_line("guild_id.txt");
    if (!raw) {
        return std::nullopt;
    }

    try {
        return static_cast<dpp::snowflake>(std::stoull(*raw));
    } catch (const std::exception&) {
        return std::nullopt;
    }
}
