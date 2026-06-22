#pragma once
#include "Admin.h"
#include "Trainee.h"
class UserFactory {
public:
    static std::shared_ptr<User> createUser(UserRole role, int id,
        const std::string& username, const std::string& password,
        const UserProfile& profile);
};

