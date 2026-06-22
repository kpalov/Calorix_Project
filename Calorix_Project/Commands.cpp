#include "Commands.h"
#include <iomanip>
// A few helper functions
static std::shared_ptr<User> getLoggedInUser() {
    auto user = Calorix::getInstance().getCurrentUser();
    if (!user) std::cout << "Please log in to the system.\n";
    return user;
}

static std::shared_ptr<Trainee> requireTraineeRole() {
    auto user = getLoggedInUser();
    if (!user) return nullptr;
    if (user->getRole() != UserRole::TRAINEE) 
        std::cout << "This command is available only for users with the TRAINEE role.\n";
    return std::dynamic_pointer_cast<Trainee>(user);
}

static std::shared_ptr<Admin> requireAdminRole() {
    auto user = getLoggedInUser();
    if (!user) return nullptr;
    if (user->getRole() != UserRole::ADMIN)
        std::cout << "This command is available only for users with the ADMIN role.\n";
    return std::dynamic_pointer_cast<Admin>(user);
}

static std::string bmiCategory(double bmi) {
    if (bmi < 18.5) return "underweight";
    if (bmi < 25.0) return "normal weight";
    if (bmi < 30.0) return "overweight";
    return "obesity";
}

RegisterCommand::RegisterCommand(std::vector<std::string> args)
    : args(std::move(args)) {
}

void RegisterCommand::execute() {
    if (args.size() != 8) { printUsage(); return; }
    auto& sys = Calorix::getInstance();
    const std::string& username = args[0];
    const std::string& password = args[1];
    if (username.empty() || password.empty()) {
        std::cout << "Username and password cannot be empty.\n"; return;
    }
    if (sys.findUserByUsername(username)) {
        std::cout << "Error: username already exists.\n"; return;
    }
    try {
        int age = Utilities::toInt(args[2]);
        double weight = Utilities::toDouble(args[3]);
        double height = Utilities::toDouble(args[4]);
        Gender gender = EnumUtilities::parseGender(args[5]);
        ActivityLevel activity = EnumUtilities::parseActivityLevel(args[6]);
        UserRole role = EnumUtilities::parseUserRole(args[7]);

        if (age <= 0 || age > 120) { std::cout << "Age must be between 1 and 120 years.\n"; return; }
        if (weight <= 0) { std::cout << "Weight must be a positive number of kilograms.\n"; return; }
        if (height <= 0) { std::cout << "Height must be a positive number of centimeters.\n"; return; }

        UserProfile profile(age, weight, height, gender, activity);
        auto user = UserFactory::createUser(role, sys.nextUserId(), username, password, profile);
        sys.addUser(user);
        std::cout << "Successfully registered user '" << username
            << "' with role " << EnumUtilities::userRoleToString(role) << ".\n";
    }
    catch (const std::exception& ex) {
        std::cout << "Invalid data: " << ex.what() << "\n";
    }
}

void RegisterCommand::printUsage() const {
    std::cout
        << "Usage: register <username> <password> <age> <weight_kg>"
        " <height_cm> <gender> <activity-level> <role>\n"
        << "  age: whole number of years, e.g. 25\n"
        << "  weight_kg: weight in kilograms, e.g. 70.5\n"
        << "  height_cm: height in centimeters, e.g. 175\n"
        << "  gender: MALE | FEMALE (M | F also accepted)\n"
        << "  activity-level: SEDENTARY | LIGHT | MODERATE | ACTIVE | VERY_ACTIVE\n"
        << "  role: TRAINEE | ADMIN\n";
}

LoginCommand::LoginCommand(std::vector<std::string> args) : args(std::move(args)) {}

void LoginCommand::execute() {
    if (args.size() < 2) { std::cout << "Usage: login <username> <password>\n"; return; }
    auto& sys = Calorix::getInstance();
    if (sys.getCurrentUser()) {
        std::cout << "You are already logged in as '"
            << sys.getCurrentUser()->getUsername() << "'. Please log out first.\n";
        return;
    }
    auto user = sys.findUserByUsername(args[0]);
    if (!user || !user->checkPassword(args[1])) {
        std::cout << "Wrong username or password.\n"; return;
    }
    sys.setCurrentUser(user);
    std::cout << "Hello, " << args[0] << "!\n";
}

void LogoutCommand::execute() {
    auto& sys = Calorix::getInstance();
    if (!sys.getCurrentUser()) { std::cout << "No user is logged in.\n"; return; }
    std::cout << "Successfully logged out '" << sys.getCurrentUser()->getUsername() << "'.\n";
    sys.setCurrentUser(nullptr);
}

void HelpCommand::execute() {
    auto user = Calorix::getInstance().getCurrentUser();
    if (!user) {
        std::cout
            << "Available commands before login:\n"
            << "  register <username> <password> <age> <weight_kg>"
            " <height_cm> <gender> <activity-level> <role>\n"
            << "      age: whole number of years, e.g. 25\n"
            << "      weight_kg: weight in kilograms, e.g. 70.5\n"
            << "      height_cm: height in centimeters, e.g. 175\n"
            << "      gender: MALE | FEMALE (M | F also accepted)\n"
            << "      activity-level: SEDENTARY | LIGHT | MODERATE | ACTIVE | VERY_ACTIVE\n"
            << "      role: TRAINEE | ADMIN\n"
            << "  login <username> <password>\n"
            << "  help\n"
            << "  end\n";
        return;
    }
    user->help(); 
}


void EndCommand::execute() {
    Calorix::getInstance().saveToFile();
    Calorix::getInstance().stop();
    std::cout << "The program has finished running.\n";
}

SetGoalsCommand::SetGoalsCommand(std::vector<std::string> args) : args(std::move(args)) {}

void SetGoalsCommand::execute() {
    auto user = requireTraineeRole();
    if (!user) return;
    if (args.size() < 3) { printUsage(); return; }
    try {
        GoalType type = EnumUtilities::parseGoalType(args[0]);
        double target = Utilities::toDouble(args[1]);
        const std::string& deadline = args[2];
        if (!Utilities::isValidDateFormat(deadline)) {
            std::cout << "Invalid deadline format. Please use YYYY-MM-DD, e.g. 2026-12-31.\n";
            return;
        }
        FitnessGoal goal(type, target, Utilities::currentDate(), deadline);
        goal.setHasGoal(true);
        user->getGoals() = goal;
        std::cout << "The goal was set successfully.\n";
    }
    catch (const std::exception& ex) {
        std::cout << "Invalid data: " << ex.what() << "\n";
    }
}

void SetGoalsCommand::printUsage() const {
    std::cout
        << "Usage: set-goals <goal-type> <target-value> <deadline>\n"
        << "  goal-type: WEIGHT_LOSS | BULKING | MAINTENANCE\n"
        << "  target-value: target weight in kg or daily kcal balance\n"
        << "  deadline: YYYY-MM-DD, e.g. 2026-12-31\n";
}

LogFoodCommand::LogFoodCommand(std::string name, double qty)
    : name(std::move(name)), qty(qty) {
}

void LogFoodCommand::execute() {
    auto user = requireTraineeRole();
    if (!user) return;
    if (qty <= 0) { std::cout << "Quantity must be a positive number of grams.\n"; return; }
    auto& sys = Calorix::getInstance();
    auto  food = sys.findFoodByName(name);
    if (!food) {
        std::cout << "Food '" << name
            << "' does not exist in the database. Ask an ADMIN to add it first.\n";
        return;
    }
    user->getFoodDiary().push_back(
        std::make_shared<FoodEntry>(sys.nextFoodEntryId(), food, qty, Utilities::currentDate()));
    std::cout << "Added " << qty << " g of '" << name << "' to the diary.\n";
}

LogExerciseCommand::LogExerciseCommand(std::string name, double duration)
    : name(std::move(name)), duration(duration) {
}

void LogExerciseCommand::execute() {
    auto user = requireTraineeRole();
    if (!user) return;
    if (duration <= 0) { std::cout << "Duration must be a positive number of minutes.\n"; return; }
    auto& sys = Calorix::getInstance();
    auto  ex = sys.findExerciseByName(name);
    if (!ex) {
        std::cout << "Exercise '" << name
            << "' does not exist in the database. Ask an ADMIN to add it first.\n";
        return;
    }
    user->getExerciseDiary().push_back(
        std::make_shared<ExerciseEntry>(
            sys.nextExerciseEntryId(), ex, duration, Utilities::currentDate()));
    std::cout << "Added exercise '" << name << "' (" << duration << " min) to the diary.\n";
}

void ViewDailySummaryCommand::execute() {
    auto user = requireTraineeRole();
    if (!user) return;
    std::string today = Utilities::currentDate();
    double totalCal = 0, totalProtein = 0, totalCarbs = 0, totalFat = 0;
    for (auto& e : user->getFoodDiary()) {
        if (e->getDate() == today) {
            totalCal += e->getCalories();
            totalProtein += e->getProtein();
            totalCarbs += e->getCarbs();
            totalFat += e->getFat();
        }
    }
    double totalBurned = 0;
    for (auto& e : user->getExerciseDiary())
        if (e->getDate() == today) totalBurned += e->getCaloriesBurned();

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Summary for " << today << "\n";
    std::cout << "Calories consumed: " << totalCal << " kcal\n";
    std::cout << "  Protein: " << totalProtein << " g\n";
    std::cout << "  Carbs: " << totalCarbs << " g\n";
    std::cout << "  Fat: " << totalFat << " g\n";
    std::cout << "Calories burned from exercise: " << totalBurned << " kcal\n";
    std::cout << "Net calorie balance: " << (totalCal - totalBurned) << " kcal\n";
}

void ViewProgressCommand::execute() {
    auto user = requireTraineeRole();
    if (!user) return;
    auto& goal = user->getGoals();
    if (!goal.hasGoal()) {
        std::cout << "You don't have a fitness goal set. Use 'set-goals' first.\n";
        return;
    }
    std::cout << std::fixed << std::setprecision(2);
    switch (goal.getType()) {
    case GoalType::WEIGHT_LOSS: {
        double diff = user->getProfile().getWeight() - goal.getTargetValue();
        if (diff <= 0) {
            std::cout << "Congratulations! You have reached your target weight.\n";
            goal.setAchieved(true);
        }
        else {
            std::cout << "You have " << diff << " kg left to reach your target weight ("
                << goal.getTargetValue() << " kg).\n";
        }
        break;
    }
    case GoalType::BULKING: {
        double diff = goal.getTargetValue() - user->getProfile().getWeight();
        if (diff <= 0) {
            std::cout << "Congratulations! You have reached your target weight.\n";
            goal.setAchieved(true);
        }
        else {
            std::cout << "You have " << diff << " kg left to reach your target weight ("
                << goal.getTargetValue() << " kg).\n";
        }
        break;
    }
    case GoalType::MAINTENANCE:
        std::cout << "Goal: maintain weight with a daily calorie balance of "
            << goal.getTargetValue() << " kcal.\n";
        break;
    }
    std::cout << "Deadline: " << goal.getDeadline() << "\n";
}

void CalculateBMICommand::execute() {
    auto user = requireTraineeRole();
    if (!user) return;
    auto& p = user->getProfile();
    if (p.getHeight() <= 0) { std::cout << "Invalid height stored in your profile.\n"; return; }
    double heightM = p.getHeight() / 100.0;
    double bmi = p.getWeight() / (heightM * heightM);
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Current BMI: " << bmi << " - " << bmiCategory(bmi) << "\n";
}

void CalculateBMRCommand::execute() {
    auto user = requireTraineeRole();
    if (!user) return;
    auto& p = user->getProfile();
    double bmr = 10 * p.getWeight() + 6.25 * p.getHeight() - 5 * p.getAge();
    bmr += (p.getGender() == Gender::MALE) ? 5 : -161;
    double tdee = bmr * EnumUtilities::activityFactor(p.getActivityLevel());
    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Basal Metabolic Rate (BMR): " << bmr << " kcal/day\n";
    std::cout << "Estimated daily expenditure (TDEE) at current activity level: "
        << tdee << " kcal/day\n";
}

GenerateWorkoutPlanCommand::GenerateWorkoutPlanCommand(std::vector<std::string> args)
    : args(std::move(args)) {
}

void GenerateWorkoutPlanCommand::execute() {
    auto user = requireTraineeRole();
    if (!user) return;
    if (args.empty()) {
        std::cout << "Usage: generate-workout-plan <duration_minutes>\n"
            << "  duration_minutes: total time you have available, in minutes, e.g. 60\n";
        return;
    }
    int durationMinutes = 0;
    try {
        durationMinutes = Utilities::toInt(args[0]);
    }
    catch (const std::exception& ex) {
        std::cout << "Invalid data: " << ex.what() << "\n"; return;
    }
    if (durationMinutes <= 0) {
        std::cout << "Duration must be a positive number.\n"; return;
    }

    const int STANDARD_DURATION = 30;
    auto& exercises = Calorix::getInstance().getExercises();
    int   n = exercises.size();
    if (n == 0) {
        std::cout << "No exercises available in the database. Ask an ADMIN to add some first.\n";
        return;
    }

    int capacity = durationMinutes;
    std::vector<std::vector<double>> dp(n + 1, std::vector<double>(capacity + 1, 0.0));
    for (int i = 1; i <= n; ++i) {
        double value = exercises[i - 1]->getCaloriesPerHour() * STANDARD_DURATION / 60.0;
        for (int w = 0; w <= capacity; ++w) {
            dp[i][w] = dp[i - 1][w];
            if (w >= STANDARD_DURATION)
                dp[i][w] = std::max(dp[i][w], dp[i - 1][w - STANDARD_DURATION] + value);
        }
    }

    std::vector<std::shared_ptr<Exercise>> chosen;
    int w = capacity;
    for (int i = n; i >= 1 && w >= 0; --i) {
        double value = exercises[i - 1]->getCaloriesPerHour() * STANDARD_DURATION / 60.0;
        if (w >= STANDARD_DURATION &&
            std::abs(dp[i][w] - (dp[i - 1][w - STANDARD_DURATION] + value)) < 1e-9 &&
            dp[i][w] != dp[i - 1][w]) {
            chosen.push_back(exercises[i - 1]);
            w -= STANDARD_DURATION;
        }
    }

    std::cout << std::fixed << std::setprecision(2);
    std::cout << "Generated workout plan (" << durationMinutes << " min) \n";
    if (chosen.empty()) {
        std::cout << "Cannot generate a plan (minimum " << STANDARD_DURATION << " min per exercise).\n";
        return;
    }
    double totalCalories = 0;
    for (auto& ex : chosen) {
        double cal = ex->getCaloriesPerHour() * STANDARD_DURATION / 60.0;
        totalCalories += cal;
        std::cout << " - " << ex->getName()
            << " (" << STANDARD_DURATION << " min, ~" << cal << " kcal)\n";
    }
    std::cout << "Total calories burned: " << totalCalories << " kcal\n";
}

AddToFavoritesCommand::AddToFavoritesCommand(std::string name) : name(std::move(name)) {}

void AddToFavoritesCommand::execute() {
    auto user = requireTraineeRole();
    if (!user) return;
    auto ex = Calorix::getInstance().findExerciseByName(name);
    if (!ex) {
        std::cout << "Exercise '" << name << "' does not exist in the database.\n";
        return;
    }
    auto& favs = user->getFavorites();
    for (auto& f : favs) {
        if (f->getName() == name) {
            std::cout << "'" << name << "' is already in favorites.\n"; return;
        }
    }
    favs.push_back(ex);
    std::cout << "'" << name << "' was added to favorites.\n";
}

void ViewFavoritesCommand::execute() {
    auto user = requireTraineeRole();
    if (!user) return;
    auto& favs = user->getFavorites();
    if (favs.empty()) { std::cout << "You have no favorite exercises.\n"; return; }
    std::cout << "Favorite exercises \n";
    for (auto& f : favs)
        std::cout << " - " << f->getName()
        << " (" << f->getCaloriesPerHour() << " kcal/hour, "
        << EnumUtilities::muscleGroupToString(f->getMuscleGroup()) << ")\n";
}

BlockUserCommand::BlockUserCommand(std::string username) : username(std::move(username)) {}

void BlockUserCommand::execute() {
    auto admin = requireAdminRole();
    if (!admin) return;
    auto& sys = Calorix::getInstance();
    auto  user = sys.findUserByUsername(username);
    if (!user) { std::cout << "User '" << username << "' does not exist.\n"; return; }
    if (sys.getCurrentUser() && sys.getCurrentUser()->getUsername() == username)
        sys.setCurrentUser(nullptr);
    sys.removeUser(username);
    std::cout << "User '" << username << "' was blocked and deleted.\n";
}

AddFoodCommand::AddFoodCommand(std::string name, double cal,
    double protein, double carbs, double fat)
    : name(std::move(name)), cal(cal), protein(protein), carbs(carbs), fat(fat) {
}

void AddFoodCommand::execute() {
    auto admin = requireAdminRole();
    if (!admin) return;
    auto& sys = Calorix::getInstance();
    if (sys.findFoodByName(name)) {
        std::cout << "Food with name '" << name << "' already exists.\n"; return;
    }
    sys.addFood(std::make_shared<Food>(sys.nextFoodId(), name, cal, protein, carbs, fat));
    std::cout << "Food '" << name << "' was added successfully.\n";
}

AddExerciseCommand::AddExerciseCommand(std::string name, double calPerHour, MuscleGroup group)
    : name(std::move(name)), calPerHour(calPerHour), group(group) {
}

void AddExerciseCommand::execute() {
    auto admin = requireAdminRole();
    if (!admin) return;
    auto& sys = Calorix::getInstance();
    if (sys.findExerciseByName(name)) {
        std::cout << "Exercise with name '" << name << "' already exists.\n"; return;
    }
    sys.addExercise(std::make_shared<Exercise>(sys.nextExerciseId(), name, calPerHour, group));
    std::cout << "Exercise '" << name << "' was added successfully.\n";
}

UpdateFoodCommand::UpdateFoodCommand(std::string name, double newCal)
    : name(std::move(name)), newCal(newCal) {
}

void UpdateFoodCommand::execute() {
    auto admin = requireAdminRole();
    if (!admin) return;
    auto food = Calorix::getInstance().findFoodByName(name);
    if (!food) { std::cout << "Food '" << name << "' does not exist.\n"; return; }
    food->setCalories(newCal);
    std::cout << "Calories of '" << name << "' were updated to " << newCal << ".\n";
}

UnknownCommand::UnknownCommand(std::string name) : name(std::move(name)) {}

void UnknownCommand::execute() {
    std::cout << "Unknown command: '" << name << "'. Type 'help' for a list of commands.\n";
}

void EmptyCommand::execute() {}