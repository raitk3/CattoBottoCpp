#include "token_loader.h"

#include "artifact_loader.h"

std::optional<std::string> load_discord_token() {
    return load_artifact_line("token.txt");
}
