#include "EnumUtilities.h"

#include <stdexcept>

Gender EnumUtilities::parseGender(const std::string& s) {
    std::string u = Utilities::toUpper(s);
    if (u == "MALE" || u == "M") return Gender::MALE;
    if (u == "FEMALE" || u == "F") return Gender::FEMALE;
    throw std::invalid_argument("invalid gender '" + s + "' (expected MALE, FEMALE, M or F)");
}
std::string EnumUtilities::genderToString(Gender g) {
    return g == Gender::MALE ? "MALE" : "FEMALE";
}

ActivityLevel EnumUtilities::parseActivityLevel(const std::string& s) {
    std::string u = Utilities::toUpper(s);
    if (u == "SEDENTARY")   return ActivityLevel::SEDENTARY;
    if (u == "LIGHT")       return ActivityLevel::LIGHT;
    if (u == "MODERATE")    return ActivityLevel::MODERATE;
    if (u == "ACTIVE")      return ActivityLevel::ACTIVE;
    if (u == "VERY_ACTIVE") return ActivityLevel::VERY_ACTIVE;
    throw std::invalid_argument(
        "invalid activity level '" + s +
        "' (expected SEDENTARY, LIGHT, MODERATE, ACTIVE or VERY_ACTIVE)");
}
std::string EnumUtilities::activityLevelToString(ActivityLevel a) {
    switch (a) {
    case ActivityLevel::SEDENTARY:   return "SEDENTARY";
    case ActivityLevel::LIGHT:       return "LIGHT";
    case ActivityLevel::MODERATE:    return "MODERATE";
    case ActivityLevel::ACTIVE:      return "ACTIVE";
    case ActivityLevel::VERY_ACTIVE: return "VERY_ACTIVE";
    }
    return "SEDENTARY";
}
double EnumUtilities::activityFactor(ActivityLevel a) {
    switch (a) {
    case ActivityLevel::SEDENTARY:   return 1.2;
    case ActivityLevel::LIGHT:       return 1.375;
    case ActivityLevel::MODERATE:    return 1.55;
    case ActivityLevel::ACTIVE:      return 1.725;
    case ActivityLevel::VERY_ACTIVE: return 1.9;
    }
    return 1.2;
}

GoalType EnumUtilities::parseGoalType(const std::string& s) {
    std::string u = Utilities::toUpper(s);
    if (u == "WEIGHT_LOSS")  return GoalType::WEIGHT_LOSS;
    if (u == "BULKING")      return GoalType::BULKING;
    if (u == "MAINTENANCE")  return GoalType::MAINTENANCE;
    throw std::invalid_argument(
        "invalid goal type '" + s + "' (expected WEIGHT_LOSS, BULKING or MAINTENANCE)");
}
std::string EnumUtilities::goalTypeToString(GoalType g) {
    switch (g) {
    case GoalType::WEIGHT_LOSS:  return "WEIGHT_LOSS";
    case GoalType::BULKING:      return "BULKING";
    case GoalType::MAINTENANCE:  return "MAINTENANCE";
    }
    return "MAINTENANCE";
}

MuscleGroup EnumUtilities::parseMuscleGroup(const std::string& s) {
    std::string u = Utilities::toUpper(s);
    if (u == "CHEST")     return MuscleGroup::CHEST;
    if (u == "BACK")      return MuscleGroup::BACK;
    if (u == "LEGS")      return MuscleGroup::LEGS;
    if (u == "SHOULDERS") return MuscleGroup::SHOULDERS;
    if (u == "ARMS")      return MuscleGroup::ARMS;
    if (u == "CORE")      return MuscleGroup::CORE;
    if (u == "CARDIO")    return MuscleGroup::CARDIO;
    throw std::invalid_argument(
        "invalid muscle group '" + s +
        "' (expected CHEST, BACK, LEGS, SHOULDERS, ARMS, CORE or CARDIO)");
}
std::string EnumUtilities::muscleGroupToString(MuscleGroup m) {
    switch (m) {
    case MuscleGroup::CHEST:     return "CHEST";
    case MuscleGroup::BACK:      return "BACK";
    case MuscleGroup::LEGS:      return "LEGS";
    case MuscleGroup::SHOULDERS: return "SHOULDERS";
    case MuscleGroup::ARMS:      return "ARMS";
    case MuscleGroup::CORE:      return "CORE";
    case MuscleGroup::CARDIO:    return "CARDIO";
    }
    return "CARDIO";
}

UserRole EnumUtilities::parseUserRole(const std::string& s) {
    std::string u = Utilities::toUpper(s);
    if (u == "TRAINEE") return UserRole::TRAINEE;
    if (u == "ADMIN")   return UserRole::ADMIN;
    throw std::invalid_argument("invalid role '" + s + "' (expected TRAINEE or ADMIN)");
}
std::string EnumUtilities::userRoleToString(UserRole r) {
    return r == UserRole::ADMIN ? "ADMIN" : "TRAINEE";
}