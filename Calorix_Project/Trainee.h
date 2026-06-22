#pragma once
#include "User.h"
#include "FitnessGoal.h"
#include "FoodEntry.h"
#include "ExerciseEntry.h"
#include <memory>

class Trainee : public User {
private:
    std::vector<std::shared_ptr<FoodEntry>> foodDiary;
    std::vector<std::shared_ptr<ExerciseEntry>> exerciseDiary;
    FitnessGoal goals;
    std::vector<std::shared_ptr<Exercise>> favoriteExercises;
public:
    Trainee(int id, std::string username, std::string password, UserProfile profile);

    void help() const override;
    UserRole getRole() const override;

    std::vector<std::shared_ptr<FoodEntry>>& getFoodDiary();
    std::vector<std::shared_ptr<ExerciseEntry>>& getExerciseDiary();
    FitnessGoal& getGoals();
    std::vector<std::shared_ptr<Exercise>>& getFavorites();
};

