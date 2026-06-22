#pragma once
#include <string>
#include <memory>

class Food {
private:
	int foodId;
	std::string name;
	double caloriesPer100g;
	double proteinPer100g;
	double carbsPer100g;
	double fatPer100g;
public:
	Food(int id, std::string name, double cal, double protein, double carbs, double fat)
		: foodId(id), name(std::move(name)), caloriesPer100g(cal),
		proteinPer100g(protein), carbsPer100g(carbs), fatPer100g(fat) {
	}

	int getId() const { return foodId; }
	const std::string& getName() const { return name; }
	double getCalories() const { return caloriesPer100g; }
	double getProtein() const { return proteinPer100g; }
	double getCarbs() const { return carbsPer100g; }
	double getFat() const { return fatPer100g; }

	void setCalories(double c) { caloriesPer100g = c; }
};


