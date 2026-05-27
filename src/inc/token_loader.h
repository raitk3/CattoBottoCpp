#pragma once

#include <optional>
#include <string>

// Read the bot token from token.txt (trimmed first line).
// Search order: next to the executable, then ./artifacts/token.txt, then ./token.txt.
std::optional<std::string> load_discord_token();
