#pragma once

#include <string>
#include <string_view>

// Encode text as International Morse (• for dit, - for dah; words separated by " / ").
// Supports A–Z, 0–9, and common punctuation (. , ? ! ' / ( ) & : ; = + - _ " $ @).
std::string to_morse(std::string_view text);

// Morse line plus Discord subtext line: "-# <original>".
std::string format_morseify_reply(std::string_view original);
