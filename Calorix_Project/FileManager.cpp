#include "FileManager.h"

FileManager::FileManager(std::string filename) : filename(std::move(filename)) {}

void FileManager::load(
    std::map<std::string, std::vector<std::string>>& sections,
    std::vector<std::shared_ptr<User>>& users,
    std::vector<std::shared_ptr<Food>>& foods,
    std::vector<std::shared_ptr<Exercise>>& exercises,
    int& nextUserId, int& nextFoodId,
    int& nextExerciseId, int& nextFoodEntryId,
    int& nextExerciseEntryId) const
{
    readSections(sections);

    if (sections.count("USERS")) {
        for (auto& line : sections.at("USERS")) {
            try {
                auto f = Utilities::split(line, ';');
                if (f.size() < 9) continue;
                int      id = Utilities::toInt(f[0]);
                UserRole role = EnumUtilities::parseUserRole(f[3]);
                UserProfile profile(
                    Utilities::toInt(f[4]), Utilities::toDouble(f[5]),
                    Utilities::toDouble(f[6]),
                    EnumUtilities::parseGender(f[7]),
                    EnumUtilities::parseActivityLevel(f[8]));
                users.push_back(UserFactory::createUser(role, id, f[1], f[2], profile));
                if (id + 1 > nextUserId) nextUserId = id + 1;
            }
            catch (const std::exception&) { continue; }
        }
    }

    if (sections.count("FOODS")) {
        for (auto& line : sections.at("FOODS")) {
            try {
                auto f = Utilities::split(line, ';');
                if (f.size() < 6) continue;
                int id = Utilities::toInt(f[0]);
                foods.push_back(std::make_shared<Food>(
                    id, f[1],
                    Utilities::toDouble(f[2]), Utilities::toDouble(f[3]),
                    Utilities::toDouble(f[4]), Utilities::toDouble(f[5])));
                if (id + 1 > nextFoodId) nextFoodId = id + 1;
            }
            catch (const std::exception&) { continue; }
        }
    }

    if (sections.count("EXERCISES")) {
        for (auto& line : sections.at("EXERCISES")) {
            try {
                auto f = Utilities::split(line, ';');
                if (f.size() < 4) continue;
                int id = Utilities::toInt(f[0]);
                exercises.push_back(std::make_shared<Exercise>(
                    id, f[1],
                    Utilities::toDouble(f[2]),
                    EnumUtilities::parseMuscleGroup(f[3])));
                if (id + 1 > nextExerciseId) nextExerciseId = id + 1;
            }
            catch (const std::exception&) { continue; }
        }
    }

    if (sections.count("FOODENTRIES")) {
        for (auto& line : sections.at("FOODENTRIES")) {
            try {
                auto f = Utilities::split(line, ';');
                if (f.size() < 5) continue;
                int  id = Utilities::toInt(f[0]);
                auto user = findUserByUsername(users, f[1]);
                auto trainee = std::dynamic_pointer_cast<Trainee>(user);
                int  foodId = Utilities::toInt(f[2]);
                auto foodIt = std::find_if(foods.begin(), foods.end(),
                    [&](auto& fo) { return fo->getId() == foodId; });
                if (trainee && foodIt != foods.end())
                    trainee->getFoodDiary().push_back(
                        std::make_shared<FoodEntry>(
                            id, *foodIt, Utilities::toDouble(f[3]), f[4]));
                if (id + 1 > nextFoodEntryId) nextFoodEntryId = id + 1;
            }
            catch (const std::exception&) { continue; }
        }
    }

    if (sections.count("EXERCISEENTRIES")) {
        for (auto& line : sections.at("EXERCISEENTRIES")) {
            try {
                auto f = Utilities::split(line, ';');
                if (f.size() < 5) continue;
                int  id = Utilities::toInt(f[0]);
                auto user = findUserByUsername(users, f[1]);
                auto trainee = std::dynamic_pointer_cast<Trainee>(user);
                int  exId = Utilities::toInt(f[2]);
                auto exIt = std::find_if(exercises.begin(), exercises.end(),
                    [&](auto& e) { return e->getId() == exId; });
                if (trainee && exIt != exercises.end())
                    trainee->getExerciseDiary().push_back(
                        std::make_shared<ExerciseEntry>(
                            id, *exIt, Utilities::toDouble(f[3]), f[4]));
                if (id + 1 > nextExerciseEntryId) nextExerciseEntryId = id + 1;
            }
            catch (const std::exception&) { continue; }
        }
    }

    if (sections.count("GOALS")) {
        for (auto& line : sections.at("GOALS")) {
            try {
                auto f = Utilities::split(line, ';');
                if (f.size() < 7) continue;
                auto user = findUserByUsername(users, f[0]);
                auto trainee = std::dynamic_pointer_cast<Trainee>(user);
                if (!trainee) continue;
                FitnessGoal goal(EnumUtilities::parseGoalType(f[1]),
                    Utilities::toDouble(f[2]), f[3], f[4]);
                goal.setAchieved(f[5] == "1");
                goal.setHasGoal(f[6] == "1");
                trainee->getGoals() = goal;
            }
            catch (const std::exception&) { continue; }
        }
    }

    if (sections.count("FAVORITES")) {
        for (auto& line : sections.at("FAVORITES")) {
            try {
                auto f = Utilities::split(line, ';');
                if (f.size() < 2) continue;
                auto user = findUserByUsername(users, f[0]);
                auto trainee = std::dynamic_pointer_cast<Trainee>(user);
                int  exId = Utilities::toInt(f[1]);
                auto exIt = std::find_if(exercises.begin(), exercises.end(),
                    [&](auto& e) { return e->getId() == exId; });
                if (trainee && exIt != exercises.end())
                    trainee->getFavorites().push_back(*exIt);
            }
            catch (const std::exception&) { continue; }
        }
    }
}

void FileManager::save(
    std::map<std::string, std::vector<std::string>>& sections,
    const std::vector<std::shared_ptr<User>>& users,
    const std::vector<std::shared_ptr<Food>>& foods,
    const std::vector<std::shared_ptr<Exercise>>& exercises) const
{
    sections.clear();
    auto& usersSec = sections["USERS"];
    auto& foodsSec = sections["FOODS"];
    auto& exercisesSec = sections["EXERCISES"];
    auto& foodEntriesSec = sections["FOODENTRIES"];
    auto& exerciseEntriesSec = sections["EXERCISEENTRIES"];
    auto& goalsSec = sections["GOALS"];
    auto& favoritesSec = sections["FAVORITES"];

    for (auto& u : users) {
        usersSec.push_back(
            std::to_string(u->getId()) + ";" +
            u->getUsername() + ";" +
            u->getPasswordRaw() + ";" +
            EnumUtilities::userRoleToString(u->getRole()) + ";" +
            std::to_string(u->getProfile().getAge()) + ";" +
            Utilities::doubleToString(u->getProfile().getWeight()) + ";" +
            Utilities::doubleToString(u->getProfile().getHeight()) + ";" +
            EnumUtilities::genderToString(u->getProfile().getGender()) + ";" +
            EnumUtilities::activityLevelToString(u->getProfile().getActivityLevel()));

        auto trainee = std::dynamic_pointer_cast<Trainee>(u);
        if (trainee) {
            for (auto& e : trainee->getFoodDiary()) {
                foodEntriesSec.push_back(
                    std::to_string(e->getId()) + ";" +
                    u->getUsername() + ";" +
                    std::to_string(e->getFood()->getId()) + ";" +
                    Utilities::doubleToString(e->getQuantity()) + ";" +
                    e->getDate());
            }
            for (auto& e : trainee->getExerciseDiary()) {
                exerciseEntriesSec.push_back(
                    std::to_string(e->getId()) + ";" +
                    u->getUsername() + ";" +
                    std::to_string(e->getExercise()->getId()) + ";" +
                    Utilities::doubleToString(e->getDuration()) + ";" +
                    e->getDate());
            }
            auto& goal = trainee->getGoals();
            if (goal.hasGoal()) {
                goalsSec.push_back(
                    u->getUsername() + ";" +
                    EnumUtilities::goalTypeToString(goal.getType()) + ";" +
                    Utilities::doubleToString(goal.getTargetValue()) + ";" +
                    goal.getStartDate() + ";" +
                    goal.getDeadline() + ";" +
                    (goal.isAchieved() ? "1" : "0") + ";" +
                    (goal.hasGoal() ? "1" : "0"));
            }
            for (auto& f : trainee->getFavorites()) {
                favoritesSec.push_back(
                    u->getUsername() + ";" + std::to_string(f->getId()));
            }
        }
    }

    for (auto& f : foods) {
        foodsSec.push_back(
            std::to_string(f->getId()) + ";" +
            f->getName() + ";" +
            Utilities::doubleToString(f->getCalories()) + ";" +
            Utilities::doubleToString(f->getProtein()) + ";" +
            Utilities::doubleToString(f->getCarbs()) + ";" +
            Utilities::doubleToString(f->getFat()));
    }

    for (auto& e : exercises) {
        exercisesSec.push_back(
            std::to_string(e->getId()) + ";" +
            e->getName() + ";" +
            Utilities::doubleToString(e->getCaloriesPerHour()) + ";" +
            EnumUtilities::muscleGroupToString(e->getMuscleGroup()));
    }

    writeSections(sections);
}
void FileManager::readSections(
    std::map<std::string, std::vector<std::string>>& sections) const
{
    sections.clear();
    std::ifstream in(filename);
    if (!in.is_open()) return; 

    std::string line, currentSection;
    while (std::getline(in, line)) {
        if (line.empty()) continue;
        if (line[0] == '#') {
            currentSection = line.substr(1);
            sections[currentSection]; 
        }
        else if (!currentSection.empty()) {
            sections[currentSection].push_back(line);
        }
    }
}

void FileManager::writeSections(
    const std::map<std::string, std::vector<std::string>>& sections) const
{
    std::ofstream out(filename, std::ios::trunc);
    for (const auto& [section, lines] : sections) {
        out << "#" << section << "\n";
        for (const auto& l : lines) out << l << "\n";
    }
}

std::shared_ptr<User> FileManager::findUserByUsername(
    const std::vector<std::shared_ptr<User>>& users,
    const std::string& username)
{
    for (auto& u : users)
        if (u->getUsername() == username) return u;
    return nullptr;
}