#include "CommandFactory.h"

std::unique_ptr<ICommand> CommandFactory::createCommand(const std::string& rawLine) {
    std::string line = Utilities::trim(rawLine);
    if (line.empty()) return std::make_unique<EmptyCommand>();

    size_t      spacePos = line.find(' ');
    std::string cmdName = (spacePos == std::string::npos)
        ? line : line.substr(0, spacePos);
    std::string rest = (spacePos == std::string::npos)
        ? "" : Utilities::trim(line.substr(spacePos + 1));

    try {
        if (cmdName == "register") {
            return std::make_unique<RegisterCommand>(Utilities::splitWhitespace(rest));
        }
        else if (cmdName == "login") {
            return std::make_unique<LoginCommand>(Utilities::splitWhitespace(rest));
        }
        else if (cmdName == "logout") {
            return std::make_unique<LogoutCommand>();
        }
        else if (cmdName == "help") {
            return std::make_unique<HelpCommand>();
        }
        else if (cmdName == "end") {
            return std::make_unique<EndCommand>();
        }
        else if (cmdName == "set-goals") {
            return std::make_unique<SetGoalsCommand>(Utilities::splitWhitespace(rest));
        }
        else if (cmdName == "log-food") {
            auto [name, values] = splitNameAndTrailing(rest, 1);
            return std::make_unique<LogFoodCommand>(name, values[0]);
        }
        else if (cmdName == "log-exercise") {
            auto [name, values] = splitNameAndTrailing(rest, 1);
            return std::make_unique<LogExerciseCommand>(name, values[0]);
        }
        else if (cmdName == "view-daily-summary") {
            return std::make_unique<ViewDailySummaryCommand>();
        }
        else if (cmdName == "view-progress") {
            return std::make_unique<ViewProgressCommand>();
        }
        else if (cmdName == "calculate-bmi") {
            return std::make_unique<CalculateBMICommand>();
        }
        else if (cmdName == "calculate-bmr") {
            return std::make_unique<CalculateBMRCommand>();
        }
        else if (cmdName == "generate-workout-plan") {
            return std::make_unique<GenerateWorkoutPlanCommand>(Utilities::splitWhitespace(rest));
        }
        else if (cmdName == "add-to-favorites") {
            return std::make_unique<AddToFavoritesCommand>(rest);
        }
        else if (cmdName == "view-favorites") {
            return std::make_unique<ViewFavoritesCommand>();
        }
        else if (cmdName == "block-user") {
            return std::make_unique<BlockUserCommand>(rest);
        }
        else if (cmdName == "add-food") {
            auto [name, values] = splitNameAndTrailing(rest, 4);
            return std::make_unique<AddFoodCommand>(
                name, values[0], values[1], values[2], values[3]);
        }
        else if (cmdName == "add-exercise") {
            auto tokens = Utilities::splitWhitespace(rest);
            if (tokens.size() < 3)
                throw std::invalid_argument("insufficient arguments");
            std::string group = tokens.back(); tokens.pop_back();
            std::string calStr = tokens.back(); tokens.pop_back();
            std::string name = joinTokens(tokens);
            return std::make_unique<AddExerciseCommand>(
                name, Utilities::toDouble(calStr), EnumUtilities::parseMuscleGroup(group));
        }
        else if (cmdName == "update-food") {
            auto [name, values] = splitNameAndTrailing(rest, 1);
            return std::make_unique<UpdateFoodCommand>(name, values[0]);
        }
        else {
            return std::make_unique<UnknownCommand>(cmdName);
        }
    }
    catch (const std::exception& ex) {
        std::cout << "Error parsing command: " << ex.what() << "\n";
        return std::make_unique<EmptyCommand>();
    }
}

std::string CommandFactory::joinTokens(const std::vector<std::string>& tokens) {
    std::string result;
    for (size_t i = 0; i < tokens.size(); ++i) {
        if (i) result += " ";
        result += tokens[i];
    }
    return result;
}

std::pair<std::string, std::vector<double>>
CommandFactory::splitNameAndTrailing(const std::string& rest, int numTrailing) {
    auto   tokens = Utilities::splitWhitespace(rest);
    size_t needed = static_cast<size_t>(numTrailing);
    if (tokens.size() <= needed)
        throw std::invalid_argument("insufficient arguments");
    std::vector<double> values;
    for (int i = 0; i < numTrailing; ++i) {
        values.insert(values.begin(), Utilities::toDouble(tokens.back()));
        tokens.pop_back();
    }
    return { joinTokens(tokens), values };
}