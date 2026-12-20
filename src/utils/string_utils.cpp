#include "utils/string_utils.h"

#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

namespace strutil {

std::string trim(const std::string& text) {
    size_t start = 0;
    while (start < text.size() && std::isspace(static_cast<unsigned char>(text[start]))) {
        ++start;
    }
    size_t end = text.size();
    while (end > start && std::isspace(static_cast<unsigned char>(text[end - 1]))) {
        --end;
    }
    return text.substr(start, end - start);
}

std::string toLower(const std::string& text) {
    std::string out = text;
    std::transform(out.begin(), out.end(), out.begin(), [](unsigned char ch) {
        return static_cast<char>(std::tolower(ch));
    });
    return out;
}

std::string replaceAll(const std::string& text,
                       const std::string& from,
                       const std::string& to) {
    if (from.empty()) {
        return text;
    }
    std::string result = text;
    size_t pos = 0;
    while ((pos = result.find(from, pos)) != std::string::npos) {
        result.replace(pos, from.size(), to);
        pos += to.size();
    }
    return result;
}

bool containsIgnoreCase(const std::string& haystack, const std::string& needle) {
    return toLower(haystack).find(toLower(needle)) != std::string::npos;
}

std::string formatClockMinutes(int totalMinutes) {
    int normalized = ((totalMinutes % 1440) + 1440) % 1440;
    int hour24 = normalized / 60;
    int minute = normalized % 60;
    std::string suffix = (hour24 >= 12) ? "PM" : "AM";
    int hour12 = hour24 % 12;
    if (hour12 == 0) {
        hour12 = 12;
    }
    std::ostringstream oss;
    oss << hour12 << ":" << std::setw(2) << std::setfill('0') << minute << " " << suffix;
    return oss.str();
}

} // namespace strutil
