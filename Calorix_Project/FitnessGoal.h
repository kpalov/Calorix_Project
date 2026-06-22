#pragma once
#include "EnumUtilities.h"
class FitnessGoal {
private:
	GoalType goalType = GoalType::MAINTENANCE;
	double targetValue = 0.0;
	std::string startDate;
	std::string deadline;
	bool achieved = false;
	bool hasGoals = false;
public:
	FitnessGoal() = default;
	FitnessGoal(GoalType type, double targetValue,
		std::string startDate, std::string deadline)
		: goalType(type), targetValue(targetValue),
		startDate(std::move(startDate)), deadline(std::move(deadline)) {
	}

	GoalType getType() const { return goalType; }
	double getTargetValue() const { return targetValue; }
	const std::string& getStartDate() const { return startDate; }
	const std::string& getDeadline() const { return deadline; }
	bool isAchieved() const { return achieved; }
	bool hasGoal() const { return hasGoals; }

	void setAchieved(bool v) { achieved = v; }
	void setHasGoal(bool v) { hasGoals = v; }

};

