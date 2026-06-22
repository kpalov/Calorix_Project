#include "Admin.h"

Admin::Admin(int id, std::string username, std::string password, UserProfile profile)
    : User(id, std::move(username), std::move(password), std::move(profile)) {
}

UserRole Admin::getRole() const { return UserRole::ADMIN; }

void Admin::help() const {
    std::cout
        << "Available commands (role: ADMIN):\n"
        << "  block-user <username>\n"
        << "  add-food <name> <calories_per_100g> <protein_per_100g>"
        " <carbs_per_100g> <fat_per_100g>\n"
        << "      the four nutrient values are numbers per 100 grams, e.g. 165 31 0 3.6\n"
        << "  add-exercise <name> <calories_burned_per_hour> <muscle-group>\n"
        << "      calories_burned_per_hour: a number, e.g. 600\n"
        << "      muscle-group: CHEST | BACK | LEGS | SHOULDERS | ARMS | CORE | CARDIO\n"
        << "  update-food <food-name> <new-calories>\n"
        << "  logout\n"
        << "  end\n";
}