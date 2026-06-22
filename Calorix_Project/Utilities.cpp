#include "Utilities.h"

#include <algorithm>
#include <cctype>
#include <cstdio>
#include <ctime>
#include <regex>

std::string Utilities::trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

std::vector<std::string> Utilities::split(const std::string& s, char delim) {
    std::vector<std::string> tokens;
    size_t start = 0;
    while (true) {
        size_t pos = s.find(delim, start);
        if (pos == std::string::npos) {
            tokens.push_back(s.substr(start));
            break;
        }
        tokens.push_back(s.substr(start, pos - start));
        start = pos + 1;
    }
    return tokens;
}

std::vector<std::string> Utilities::splitWhitespace(const std::string& s) {
    std::vector<std::string> tokens;
    size_t i = 0, n = s.size();
    while (i < n) {
        while (i < n && isSpace(s[i])) ++i;
        size_t start = i;
        while (i < n && !isSpace(s[i])) ++i;
        if (i > start) tokens.push_back(s.substr(start, i - start));
    }
    return tokens;
}

std::string Utilities::toUpper(const std::string& s) {
    std::string r = s;
    std::transform(r.begin(), r.end(), r.begin(),
        [](unsigned char c) { return std::toupper(c); });
    return r;
}

double Utilities::toDouble(const std::string& s) { return std::stod(s); }
int    Utilities::toInt(const std::string& s) { return std::stoi(s); }

std::string Utilities::doubleToString(double value) {
	return std::to_string(value);
}

std::string Utilities::currentDate() {
    std::time_t t = std::time(nullptr);
    std::tm tmStruct{};
#if defined(_WIN32)
    localtime_s(&tmStruct, &t);
#else
    localtime_r(&t, &tmStruct);
#endif
    char buffer[16];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d", &tmStruct);
    return std::string(buffer);
}

bool Utilities::isValidDateFormat(const std::string& s) {
    std::regex date("[0-9]{4}-[0-9]{2}-[0-9]{2}");
	if (!std::regex_match(s, date)) return false;
	return true;
}

bool Utilities::isSpace(char c) {
    return c == ' ' || c == '\t' || c == '\r' || c == '\n';
}