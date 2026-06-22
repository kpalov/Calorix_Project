#pragma once
#include "Food.h"
constexpr double HUNDRED_GRAMS = 100.0;
class FoodEntry {
private:
    int entryId;
    std::shared_ptr<Food> food;
    double quantityGrams;
    std::string date;
public:
    FoodEntry(int id, std::shared_ptr<Food> food, double quantityGrams, std::string date)
        : entryId(id), food(std::move(food)),
        quantityGrams(quantityGrams), date(std::move(date)) {
    }

    int getId() const { return entryId; }
    std::shared_ptr<Food> getFood() const { return food; }
    double getQuantity() const { return quantityGrams; }
    const std::string& getDate() const { return date; }

    double getCalories() const { return food->getCalories() * quantityGrams / HUNDRED_GRAMS; }
    double getProtein() const { return food->getProtein() * quantityGrams / HUNDRED_GRAMS; }
    double getCarbs() const { return food->getCarbs() * quantityGrams / HUNDRED_GRAMS; }
    double getFat() const { return food->getFat() * quantityGrams / HUNDRED_GRAMS; }
};

