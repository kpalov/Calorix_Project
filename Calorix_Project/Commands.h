#pragma once
#include "Calorix.h"
class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute() = 0;
};

class RegisterCommand : public ICommand {
public:
    explicit RegisterCommand(std::vector<std::string> args);
    void execute() override;
private:
    void printUsage() const;
    std::vector<std::string> args;
};

class LoginCommand : public ICommand {
public:
    explicit LoginCommand(std::vector<std::string> args);
    void execute() override;
private:
    std::vector<std::string> args;
};

class LogoutCommand : public ICommand {
public:
    void execute() override;
};

class HelpCommand : public ICommand {
public:
    void execute() override;
};

class EndCommand : public ICommand {
public:
    void execute() override;
};

class SetGoalsCommand : public ICommand {
public:
    explicit SetGoalsCommand(std::vector<std::string> args);
    void execute() override;
private:
    void printUsage() const;
    std::vector<std::string> args;
};

class LogFoodCommand : public ICommand {
public:
    LogFoodCommand(std::string name, double qty);
    void execute() override;
private:
    std::string name;
    double qty;
};

class LogExerciseCommand : public ICommand {
public:
    LogExerciseCommand(std::string name, double duration);
    void execute() override;
private:
    std::string name;
    double duration;
};

class ViewDailySummaryCommand : public ICommand {
public:
    void execute() override;
};

class ViewProgressCommand : public ICommand {
public:
    void execute() override;
};

class CalculateBMICommand : public ICommand {
public:
    void execute() override;
};

class CalculateBMRCommand : public ICommand {
public:
    void execute() override;
};

class GenerateWorkoutPlanCommand : public ICommand {
public:
    explicit GenerateWorkoutPlanCommand(std::vector<std::string> args);
    void execute() override;
private:
    std::vector<std::string> args;
};

class AddToFavoritesCommand : public ICommand {
public:
    explicit AddToFavoritesCommand(std::string name);
    void execute() override;
private:
    std::string name;
};

class ViewFavoritesCommand : public ICommand {
public:
    void execute() override;
};

class BlockUserCommand : public ICommand {
public:
    explicit BlockUserCommand(std::string username);
    void execute() override;
private:
    std::string username;
};

class AddFoodCommand : public ICommand {
public:
    AddFoodCommand(std::string name, double cal, double protein, double carbs, double fat);
    void execute() override;
private:
    std::string name;
    double cal, protein, carbs, fat;
};

class AddExerciseCommand : public ICommand {
public:
    AddExerciseCommand(std::string name, double calPerHour, MuscleGroup group);
    void execute() override;
private:
    std::string name;
    double calPerHour;
    MuscleGroup group;
};

class UpdateFoodCommand : public ICommand {
public:
    UpdateFoodCommand(std::string name, double newCal);
    void execute() override;
private:
    std::string name;
    double newCal;
};

class UnknownCommand : public ICommand {
public:
    explicit UnknownCommand(std::string name);
    void execute() override;
private:
    std::string name;
};

class EmptyCommand : public ICommand {
public:
    void execute() override;
};


