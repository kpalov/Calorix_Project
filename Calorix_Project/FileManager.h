#pragma once
#include "UserFactory.h"
#include <map>
#include <fstream>
class FileManager {
private:
    void readSections(std::map<std::string, std::vector<std::string>>& sections) const;
    void writeSections(const std::map<std::string, std::vector<std::string>>& sections) const;

    static std::shared_ptr<User> findUserByUsername(
        const std::vector<std::shared_ptr<User>>& users,
        const std::string& username);

    std::string filename;
public:
    explicit FileManager(std::string filename);

    void load(std::map<std::string, std::vector<std::string>>& sections,
        std::vector<std::shared_ptr<User>>& users,
        std::vector<std::shared_ptr<Food>>& foods,
        std::vector<std::shared_ptr<Exercise>>& exercises,
        int& nextUserId, int& nextFoodId,
        int& nextExerciseId, int& nextFoodEntryId,
        int& nextExerciseEntryId) const;

    void save(std::map<std::string, std::vector<std::string>>& sections,
        const std::vector<std::shared_ptr<User>>& users,
        const std::vector<std::shared_ptr<Food>>& foods,
        const std::vector<std::shared_ptr<Exercise>>& exercises) const;
};

