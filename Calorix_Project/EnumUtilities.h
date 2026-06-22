#pragma once
#include <string>
#include "Utilities.h"

enum class Gender { MALE, FEMALE };
enum class ActivityLevel { SEDENTARY, LIGHT, MODERATE, ACTIVE, VERY_ACTIVE };
enum class GoalType { WEIGHT_LOSS, BULKING, MAINTENANCE };
enum class MuscleGroup { CHEST, BACK, LEGS, SHOULDERS, ARMS, CORE, CARDIO };
enum class UserRole { TRAINEE, ADMIN };
class EnumUtilities {
public:
    EnumUtilities() = delete;

    static Gender parseGender(const std::string& s);
    static std::string genderToString(Gender g);

    static ActivityLevel parseActivityLevel(const std::string& s);
    static std::string activityLevelToString(ActivityLevel a);
    static double activityFactor(ActivityLevel a);

    static GoalType parseGoalType(const std::string& s);
    static std::string goalTypeToString(GoalType g);

    static MuscleGroup parseMuscleGroup(const std::string& s);
    static std::string muscleGroupToString(MuscleGroup m);

    static UserRole parseUserRole(const std::string& s);
    static std::string userRoleToString(UserRole r);
};

