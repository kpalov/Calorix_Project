#pragma once
#include <string>
#include <vector>

class Utilities {
private:
    static bool isSpace(char c);
public:
    Utilities() = delete;

    static std::string trim(const std::string& s);
    static std::vector<std::string> split(const std::string& s, char delim);
    static std::vector<std::string> splitWhitespace(const std::string& s);
    static std::string toUpper(const std::string& s);
    static double toDouble(const std::string& s);
    static int toInt(const std::string& s);
    static std::string doubleToString(double value);
    static std::string currentDate();
    static bool isValidDateFormat(const std::string& s);


};

