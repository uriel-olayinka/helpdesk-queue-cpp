#pragma once
#include <cctype>
#include <sstream>
#include <string>
#include <vector>

// Removes spaces, tabs and \r from both ends of a string
inline std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r");
    return s.substr(start, end - start + 1);
}

// Converts text made only of digits to a number, or returns -1
inline int toWholeNumber(const std::string& text) {
    if (text.empty() || text.size() > 6) return -1;
    for (char c : text)
        if (!std::isdigit(static_cast<unsigned char>(c))) return -1;
    return std::stoi(text);
}

// Converts text to a positive whole number, or returns -1
inline int toPositiveInt(const std::string& text) {
    int value = toWholeNumber(text);
    return value > 0 ? value : -1;
}

// Converts "HH:MM" to minutes after midnight, or returns -1
inline int parseTime(const std::string& text) {
    size_t colon = text.find(':');
    if (colon == std::string::npos || text.size() - colon != 3) return -1;
    int h = toWholeNumber(text.substr(0, colon));
    int m = toWholeNumber(text.substr(colon + 1));
    if (h < 0 || h > 23 || m < 0 || m > 59) return -1;
    return h * 60 + m;
}

// Converts minutes after midnight to "HH:MM"
inline std::string formatTime(int minutes) {
    std::string h = std::to_string(minutes / 60);
    std::string m = std::to_string(minutes % 60);
    if (h.size() < 2) h = "0" + h;
    if (m.size() < 2) m = "0" + m;
    return h + ":" + m;
}

// Splits one CSV line on commas into trimmed fields
inline std::vector<std::string> splitCsv(const std::string& line) {
    std::vector<std::string> fields;
    std::stringstream in(line);
    std::string field;
    while (std::getline(in, field, ',')) fields.push_back(trim(field));
    return fields;
}