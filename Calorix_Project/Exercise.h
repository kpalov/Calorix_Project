#pragma once
#include "EnumUtilities.h"
class Exercise {
private:
    int exerciseId;
    std::string name;
    double caloriesBurnedPerHour;
    MuscleGroup muscleGroup;
public:
    Exercise(int id, std::string name, double calPerHour, MuscleGroup group)
        : exerciseId(id), name(std::move(name)),
        caloriesBurnedPerHour(calPerHour), muscleGroup(group) {
    }

    int getId() const { return exerciseId; }
    const std::string& getName() const { return name; }
    double getCaloriesPerHour() const { return caloriesBurnedPerHour; }
    MuscleGroup getMuscleGroup()const { return muscleGroup; }
};

