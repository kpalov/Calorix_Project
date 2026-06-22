#include "Calorix.h"
#include "CommandFactory.h"
Calorix& Calorix::getInstance() {
    static Calorix instance("calorix_data.txt");
    return instance;
}

Calorix::Calorix(std::string filename)
    : fileManager(std::make_unique<FileManager>(std::move(filename)))
{
    loadFromFile();
}

void Calorix::run() {
    std::cout << "=== Welcome to Calorix - a fitness activity tracking system ===\n";
    std::cout << "Type 'help' for a list of commands or 'end' to exit.\n";
    std::string line;
    while (running_ && std::getline(std::cin, line)) {
        auto command = CommandFactory::createCommand(line);
        command->execute();
    }
    if (running_) saveToFile(); 
}


std::vector<std::shared_ptr<User>>& Calorix::getUsers() { return users; }
std::vector<std::shared_ptr<Food>>& Calorix::getFoods() { return foods; }
std::vector<std::shared_ptr<Exercise>>& Calorix::getExercises() { return exercises; }

std::shared_ptr<User> Calorix::getCurrentUser() const { return currentUser; }
void Calorix::setCurrentUser(std::shared_ptr<User> user) { currentUser = std::move(user); }

std::shared_ptr<User> Calorix::findUserByUsername(const std::string& name) const {
    for (auto& u : users) if (u->getUsername() == name) return u;
    return nullptr;
}
std::shared_ptr<Food> Calorix::findFoodByName(const std::string& name) const {
    for (auto& f : foods) if (f->getName() == name) return f;
    return nullptr;
}
std::shared_ptr<Exercise> Calorix::findExerciseByName(const std::string& name) const {
    for (auto& e : exercises) if (e->getName() == name) return e;
    return nullptr;
}

void Calorix::addUser(std::shared_ptr<User> user) { users.push_back(std::move(user)); }
void Calorix::addFood(std::shared_ptr<Food> food) { foods.push_back(std::move(food)); }
void Calorix::addExercise(std::shared_ptr<Exercise> ex) { exercises.push_back(std::move(ex)); }

void Calorix::removeUser(const std::string& username) {
    users.erase(
        std::remove_if(users.begin(), users.end(),
            [&](const std::shared_ptr<User>& user) { return user->getUsername() == username; }),
        users.end());
}

int Calorix::nextUserId() { return nextUserId_++; }
int Calorix::nextFoodId() { return nextFoodId_++; }
int Calorix::nextExerciseId() { return nextExerciseId_++; }
int Calorix::nextFoodEntryId() { return nextFoodEntryId_++; }
int Calorix::nextExerciseEntryId() { return nextExerciseEntryId_++; }

void Calorix::loadFromFile() {
    fileManager->load(sections, users, foods, exercises,
        nextUserId_, nextFoodId_, nextExerciseId_,
        nextFoodEntryId_, nextExerciseEntryId_);
}
void Calorix::saveToFile() {
    fileManager->save(sections, users, foods, exercises);
    std::cout << "The system state was saved successfully.\n";
}

void Calorix::stop() { running_ = false; }
bool Calorix::isRunning() const { return running_; }