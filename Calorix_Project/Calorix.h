#pragma once
#include "UserFactory.h"
#include "FileManager.h"
class Calorix {
private:
    explicit Calorix(std::string filename);
    ~Calorix() = default;

    std::unique_ptr<FileManager> fileManager;
    std::map<std::string, std::vector<std::string>> sections;
    std::vector<std::shared_ptr<User>> users;
    std::vector<std::shared_ptr<Food>> foods;
    std::vector<std::shared_ptr<Exercise>> exercises;
    std::shared_ptr<User> currentUser;
    int  nextUserId_ = 1;
    int  nextFoodId_ = 1;
    int  nextExerciseId_ = 1;
    int  nextFoodEntryId_ = 1;
    int  nextExerciseEntryId_ = 1;
    bool running_ = true;
public:
    static Calorix& getInstance();

    Calorix(const Calorix&) = delete;
    Calorix& operator=(const Calorix&) = delete;

    void run(); 

    std::vector<std::shared_ptr<User>>& getUsers();
    std::vector<std::shared_ptr<Food>>& getFoods();
    std::vector<std::shared_ptr<Exercise>>& getExercises();

    std::shared_ptr<User> getCurrentUser() const;
    void setCurrentUser(std::shared_ptr<User> user);

    std::shared_ptr<User> findUserByUsername(const std::string& name) const;
    std::shared_ptr<Food> findFoodByName(const std::string& name) const;
    std::shared_ptr<Exercise> findExerciseByName(const std::string& name) const;

    void addUser(std::shared_ptr<User> user);
    void removeUser(const std::string& username);
    void addFood(std::shared_ptr<Food> food);
    void addExercise(std::shared_ptr<Exercise> ex);

    int nextUserId();
    int nextFoodId();
    int nextExerciseId();
    int nextFoodEntryId();
    int nextExerciseEntryId();

    void loadFromFile();
    void saveToFile();

    void stop();
    bool isRunning() const;

};

