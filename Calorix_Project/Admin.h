#pragma once
#include "User.h"
class Admin : public User {
public:
    Admin(int id, std::string username, std::string password, UserProfile profile);

    void help() const override;
    UserRole getRole() const override;
};

