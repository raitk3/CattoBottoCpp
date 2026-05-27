#include <chrono>
#include <dpp/dpp.h>
#include <iostream>
#include <spdlog/spdlog.h>
#include <thread>

#include "bot_config.h"
#include "cogs/chat_cog.h"
#include "cogs/cog_manager.h"
#include "cogs/experimental_cog.h"
#include "cogs/miscellaneous_cog.h"
#include "guild_loader.h"
#include "token_loader.h"

#if defined(_WIN32)
#include <windows.h>
#endif

namespace {

void wait_before_exit() {
#if defined(_WIN32)
    if (AttachConsole(ATTACH_PARENT_PROCESS) || AllocConsole()) {
        std::cout << "\nPress Enter to close...";
        std::cout.flush();
        std::cin.get();
    } else {
        std::this_thread::sleep_for(std::chrono::seconds(8));
    }
#else
    std::this_thread::sleep_for(std::chrono::seconds(8));
#endif
}

void print_usage() {
    std::cout
        << "CattoBottoCpp\n"
        << "  (no args)     Production: global slash commands\n"
        << "  --dev         Development: guild slash commands (fast refresh)\n"
        << "                Requires artifacts/guild_id.txt with your test server ID\n"
        << "  --help, -h    Show this help\n";
}

}  // namespace

int main(int argc, char** argv) {
    BotConfig config;
    if (!parse_command_line(argc, argv, config)) {
        print_usage();
        return 0;
    }

    const auto token = load_discord_token();
    if (!token) {
        spdlog::error(
            "Could not read bot token. Place your token in artifacts/token.txt "
            "(one line, no quotes) next to the executable.");
        wait_before_exit();
        return 1;
    }

    if (config.dev_mode) {
        const auto guild_id = load_dev_guild_id();
        if (!guild_id) {
            spdlog::error(
                "Dev mode requires artifacts/guild_id.txt with your test server's numeric ID "
                "(one line). Enable Developer Mode in Discord, right-click the server, Copy ID.");
            wait_before_exit();
            return 1;
        }
        config.dev_guild_id = *guild_id;
        spdlog::set_level(spdlog::level::debug);
        spdlog::info("Development mode enabled (guild {}, debug logging)", config.dev_guild_id);
    }

    dpp::cluster bot(*token);

    CogManager cogs(config);
    cogs.add_cog<Chat>();
    cogs.add_cog<Miscellaneous>();
    cogs.add_cog<Experimental>();

    bot.on_log([](const dpp::log_t& event) {
        if (event.severity > dpp::ll_trace) {
            spdlog::info("{}", event.message);
        }
    });

    bot.on_slashcommand([&cogs](const dpp::slashcommand_t& event) {
        if (!cogs.dispatch(event)) {
            spdlog::warn("Unhandled slash command: {}", event.command.get_command_name());
        }
    });

    bot.on_ready([&bot, &cogs, &config](const dpp::ready_t& event) {
        if (dpp::run_once<struct register_cog_commands>()) {
            cogs.register_commands(bot);
        }
        if (config.dev_mode) {
            spdlog::info("Logged in as {} [DEV] — commands scoped to guild {}",
                bot.me.username, config.dev_guild_id);
        } else {
            spdlog::info("Logged in as {} — global commands", bot.me.username);
        }
    });

    spdlog::info("Starting CattoBottoCpp...");
    try {
        bot.start(dpp::st_wait);
    } catch (const std::exception& ex) {
        spdlog::error("Fatal error: {}", ex.what());
        wait_before_exit();
        return 1;
    }
    return 0;
}
