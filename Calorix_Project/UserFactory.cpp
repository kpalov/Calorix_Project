#include "UserFactory.h"

std::shared_ptr<User> UserFactory::createUser(UserRole role, int id, 
    const std::string& username, const std::string& password, const UserProfile& profile)
{
    if (role == UserRole::ADMIN)
        return std::make_shared<Admin>(id, username, password, profile);
    return std::make_shared<Trainee>(id, username, password, profile);
}
