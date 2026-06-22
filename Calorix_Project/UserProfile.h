#pragma once
#include "EnumUtilities.h"
class UserProfile {
private:
    int age = 0;
    double weight = 0.0;
    double height = 0.0;
    Gender gender = Gender::MALE;
    ActivityLevel activityLevel = ActivityLevel::SEDENTARY;
public:
    UserProfile() = default;
    UserProfile(int age, double weight, double height,
        Gender gender, ActivityLevel activityLevel)
        : age(age), weight(weight), height(height),
        gender(gender), activityLevel(activityLevel) {
    }

    int getAge() const { return age; }
    double getWeight() const { return weight; }
    double getHeight() const { return height; }
    Gender getGender() const { return gender; }
    ActivityLevel getActivityLevel() const { return activityLevel; }

    void setWeight(double w) { weight = w; }
    void setActivityLevel(ActivityLevel a) { activityLevel = a; }
};


