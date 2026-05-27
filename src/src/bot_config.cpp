#include "bot_config.h"

#include <string_view>

bool parse_command_line(int argc, char** argv, BotConfig& config) {
    for (int i = 1; i < argc; ++i) {
        const std::string_view arg(argv[i]);
        if (arg == "--dev") {
            config.dev_mode = true;
            continue;
        }
        if (arg == "--help" || arg == "-h") {
            return false;
        }
    }
    return true;
}
