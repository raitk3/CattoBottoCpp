#include "util/morse.h"

#include <cctype>
#include <sstream>
#include <unordered_map>

namespace {

const std::unordered_map<char, const char*> kMorseTable = {
    // Letters
    {'A', ".-"},   {'B', "-..."}, {'C', "-.-."}, {'D', "-.."},  {'E', "."},
    {'F', "..-."}, {'G', "--."},  {'H', "...."}, {'I', ".."},   {'J', ".---"},
    {'K', "-.-"},  {'L', ".-.."}, {'M', "--"},   {'N', "-."},   {'O', "---"},
    {'P', ".--."}, {'Q', "--.-"}, {'R', ".-."},  {'S', "..."},  {'T', "-"},
    {'U', "..-"},  {'V', "...-"}, {'W', ".--"},  {'X', "-..-"}, {'Y', "-.--"},
    {'Z', "--.."},
    // Digits
    {'0', "-----"}, {'1', ".----"}, {'2', "..---"}, {'3', "...--"}, {'4', "....-"},
    {'5', "....."}, {'6', "-...."}, {'7', "--..."}, {'8', "---.."}, {'9', "----."},
    // Punctuation (ITU International Morse)
    {'.', ".-.-.-"},  {',', "--..--"},  {'?', "..--.."},  {'\'', ".----."},
    {'!', "-.-.--"},  {'/', "-..-."},   {'(', "-.--."},   {')', "-.--.-"},
    {'&', ".-..."},   {':', "---..."},  {';', "-.-.-."},  {'=', "-...-"},
    {'+', ".-.-."},   {'-', "-....-"},  {'_', "..--.-"},  {'"', ".-..-."},
    {'$', "...-..-"}, {'@', ".--.-."},
};

const char* morse_pattern_for(unsigned char raw) {
    if (std::isalnum(raw)) {
        const auto it = kMorseTable.find(
            static_cast<char>(std::toupper(raw)));
        return it != kMorseTable.end() ? it->second : nullptr;
    }

    const auto it = kMorseTable.find(static_cast<char>(raw));
    return it != kMorseTable.end() ? it->second : nullptr;
}

void append_morse_pattern(std::ostringstream& out, const char* pattern) {
    for (; *pattern != '\0'; ++pattern) {
        if (*pattern == '.') {
            out << "\xe2\x80\xa2";  // • (UTF-8)
        } else {
            out << *pattern;
        }
    }
}

}  // namespace

std::string to_morse(std::string_view text) {
    std::ostringstream out;
    bool emitted = false;
    bool pending_word_gap = false;

    for (size_t i = 0; i < text.size(); ++i) {
        const unsigned char raw = static_cast<unsigned char>(text[i]);
        if (std::isspace(raw)) {
            pending_word_gap = true;
            continue;
        }

        const char* pattern = morse_pattern_for(raw);
        if (pattern == nullptr) {
            continue;
        }

        if (emitted) {
            if (pending_word_gap) {
                out << " / ";
                pending_word_gap = false;
            } else {
                out << ' ';
            }
        }
        pending_word_gap = false;
        append_morse_pattern(out, pattern);
        emitted = true;
    }

    return out.str();
}

std::string format_morseify_reply(std::string_view original) {
    const std::string morse = to_morse(original);
    if (morse.empty()) {
        return {};
    }
    return morse + "\n-# " + std::string(original);
}
