#ifndef ASHEN_STRING_UTILS_H
#define ASHEN_STRING_UTILS_H

#include <string>
#include <vector>

namespace strutil {

// Remove leading and trailing whitespace.
std::string trim(const std::string& text);

// Convert ASCII letters to lowercase.
std::string toLower(const std::string& text);

// Replace all occurrences of `from` with `to`.
std::string replaceAll(const std::string& text,
                       const std::string& from,
                       const std::string& to);

// Case-insensitive substring check.
bool containsIgnoreCase(const std::string& haystack, const std::string& needle);

// Format minutes since 00:00 (e.g. 1430 -> "11:50 PM").
std::string formatClockMinutes(int totalMinutes);

} // namespace strutil

#endif
