#include "cogs/cog_manager.h"

#include <algorithm>
#include <cctype>
#include <exception>
#include <sstream>
#include <spdlog/spdlog.h>
#include <string_view>

#include "interaction_utils.h"

namespace {

constexpr std::string_view kHelpIntro = "Rait wanted to do a bot, so uhh...here it is!";
constexpr std::size_t kCommandColumnWidth = 18;

bool equals_ignore_case(std::string_view a, std::string_view b) {
    if (a.size() != b.size()) {
        return false;
    }
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (std::tolower(static_cast<unsigned char>(a[i])) !=
            std::tolower(static_cast<unsigned char>(b[i]))) {
            return false;
        }
    }
    return true;
}

std::string category_heading(std::string_view cog_name) {
    if (equals_ignore_case(cog_name, "Experimental")) {
        return "__Experimental__:";
    }
    return std::string(cog_name) + ":";
}

void append_command_line(std::ostringstream& out, const std::string& command_name,
                         const std::string& description) {
    out << "  " << command_name;
    if (command_name.size() < kCommandColumnWidth) {
        out << std::string(kCommandColumnWidth - command_name.size(), ' ');
    }
    if (!description.empty()) {
        out << description;
    }
    out << '\n';
}

void append_category(std::ostringstream& out, std::string_view cog_name,
                     const std::vector<CogCommand>& commands) {
    if (commands.empty()) {
        return;
    }

    out << category_heading(cog_name) << '\n';
    for (const auto& cmd : commands) {
        append_command_line(out, cmd.command.name, cmd.command.description);
    }
}

std::string wrap_code_block(const std::string& body) {
    return "```\n" + body + "```";
}

}  // namespace

CogManager::CogManager(BotConfig config) : config_(config) {}

CogCommand CogManager::help_command(dpp::snowflake application_id) const {
    dpp::slashcommand cmd("help", "List all commands grouped by cog", application_id);
    cmd.add_option(dpp::command_option(
        dpp::co_string, "category", "Cog name for detailed help (e.g. Chat, Experimental)", false));
    return {
        cmd,
        [this](const dpp::slashcommand_t& event) {
            const auto application_id = event.command.application_id;

            if (const auto category = get_string_parameter(event, "category")) {
                reply_text(event, build_category_help_text(application_id, *category));
            } else {
                reply_text(event, build_help_text(application_id));
            }
        },
    };
}

std::vector<dpp::slashcommand> CogManager::all_commands(dpp::snowflake application_id) const {
    std::vector<dpp::slashcommand> commands;
    commands.push_back(help_command(application_id).command);

    for (const auto& cog : cogs_) {
        const auto cog_commands = cog->commands(application_id);
        for (const auto& cog_command : cog_commands) {
            commands.push_back(cog_command.command);
        }
    }
    return commands;
}

std::string CogManager::build_help_text(dpp::snowflake application_id) const {
    std::ostringstream body;
    body << kHelpIntro << "\n\n";

    for (const auto& cog : cogs_) {
        append_category(body, cog->name(), cog->commands(application_id));
    }

    body << "No Category:\n";
    const auto help = help_command(application_id);
    append_command_line(body, help.command.name, help.command.description);

    body << "\nUse /help command for more info on a command.\n";
    body << "You can also type /help category for more info on a category.\n";

    return wrap_code_block(body.str());
}

std::string CogManager::build_category_help_text(dpp::snowflake application_id,
                                                 std::string_view category) const {
    for (const auto& cog : cogs_) {
        if (!equals_ignore_case(cog->name(), category)) {
            continue;
        }

        const auto commands = cog->commands(application_id);
        std::ostringstream body;
        body << category_heading(cog->name()) << "\n\n";
        for (const auto& cmd : commands) {
            append_command_line(body, cmd.command.name, cmd.command.description);
        }
        body << "\nUse /help for the full command list.\n";
        return wrap_code_block(body.str());
    }

    std::ostringstream body;
    body << "Unknown category: " << category << "\n\nAvailable categories:\n";
    for (const auto& cog : cogs_) {
        body << "  " << cog->name() << '\n';
    }
    return wrap_code_block(body.str());
}

bool CogManager::dispatch_command(const CogCommand& command,
                                  const dpp::slashcommand_t& event) const {
    spdlog::info("Command /{} called", command.command.name);
    try {
        command.handler(event);
    } catch (const std::exception& ex) {
        spdlog::error("/{} error: {}", command.command.name, ex.what());
        reply_ephemeral(event, "Command failed unexpectedly. Check bot logs.");
    }
    return true;
}

bool CogManager::dispatch(const dpp::slashcommand_t& event) const {
    const auto command_name = event.command.get_command_name();
    const auto help = help_command(event.command.application_id);
    if (help.command.name == command_name) {
        return dispatch_command(help, event);
    }

    for (const auto& cog : cogs_) {
        for (const auto& command : cog->commands(event.command.application_id)) {
            if (command.command.name == command_name) {
                return dispatch_command(command, event);
            }
        }
    }
    return false;
}

void CogManager::register_commands(dpp::cluster& bot) const {
    const auto commands = all_commands(bot.me.id);

    const auto on_done = [](const dpp::confirmation_callback_t& callback) {
        if (callback.is_error()) {
            spdlog::error("Failed to register slash commands: {}",
                callback.get_error().human_readable);
        } else {
            spdlog::info("Slash commands registered successfully");
        }
    };

    if (config_.dev_mode) {
        spdlog::info("Registering guild slash commands for dev server {}", config_.dev_guild_id);
        bot.guild_bulk_command_create(commands, config_.dev_guild_id, on_done);
    } else {
        spdlog::info("Registering global slash commands");
        bot.global_bulk_command_create(commands, on_done);
    }
}
