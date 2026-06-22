#include "Trainee.h"

Trainee::Trainee(int id, std::string username, std::string password, UserProfile profile)
    : User(id, std::move(username), std::move(password), std::move(profile)) {
}

UserRole Trainee::getRole() const { return UserRole::TRAINEE; }

void Trainee::help() const {
    std::cout
        << "Available commands (role: TRAINEE):\n"
        << "  set-goals <goal-type> <target-value> <deadline>\n"
        << "      goal-type: WEIGHT_LOSS | BULKING | MAINTENANCE\n"
        << "      target-value: target weight in kg (WEIGHT_LOSS / BULKING) or target\n"
        << "                     daily kcal balance (MAINTENANCE)\n"
        << "      deadline: a date in format YYYY-MM-DD, e.g. 2026-12-31\n"
        << "  log-food <food-name> <quantity_grams>\n"
        << "      quantity_grams: amount eaten, in grams, e.g. 150\n"
        << "  log-exercise <exercise-name> <duration_minutes>\n"
        << "      duration_minutes: how long you exercised, in minutes, e.g. 45\n"
        << "  view-daily-summary\n"
        << "  view-progress\n"
        << "  calculate-bmi\n"
        << "  calculate-bmr\n"
        << "  generate-workout-plan <duration_minutes>\n"
        << "      duration_minutes: total time you have available, in minutes, e.g. 60\n"
        << "  add-to-favorites <exercise-name>\n"
        << "  view-favorites\n"
        << "  logout\n"
        << "  end\n";
}

std::vector<std::shared_ptr<FoodEntry>>& Trainee::getFoodDiary() { return foodDiary; }
std::vector<std::shared_ptr<ExerciseEntry>>& Trainee::getExerciseDiary() { return exerciseDiary; }
FitnessGoal& Trainee::getGoals() { return goals; }
std::vector<std::shared_ptr<Exercise>>& Trainee::getFavorites() { return favoriteExercises; }
