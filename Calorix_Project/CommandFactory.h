#pragma once
#include "Commands.h"
class CommandFactory {
private:
    static std::string joinTokens(const std::vector<std::string>& tokens);
    static std::pair<std::string, std::vector<double>>
        splitNameAndTrailing(const std::string& rest, int numTrailing);
public:
    static std::unique_ptr<ICommand> createCommand(const std::string& rawLine);
};

