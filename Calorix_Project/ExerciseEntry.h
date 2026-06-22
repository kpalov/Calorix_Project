#pragma once
#include "Exercise.h"
#include <memory>
constexpr double SIXTY_MINUTES = 60.0;
class ExerciseEntry {
private:
    int entryId;
    std::shared_ptr<Exercise> exercise;
    double durationMinutes;
    std::string date;
public:
    ExerciseEntry(int id, std::shared_ptr<Exercise> exercise,
        double durationMinutes, std::string date)
        : entryId(id), exercise(std::move(exercise)),
        durationMinutes(durationMinutes), date(std::move(date)) {
    }

    int getId() const { return entryId; }
    std::shared_ptr<Exercise> getExercise() const { return exercise; }
    double getDuration() const { return durationMinutes; }
    const std::string& getDate() const { return date; }

    double getCaloriesBurned() const {
        return exercise->getCaloriesPerHour() * durationMinutes / SIXTY_MINUTES;
    }

};

