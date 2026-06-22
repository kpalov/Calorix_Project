#pragma once
#include "UserProfile.h"
#include <iostream>
class User {
private:
    int userId;
    std::string username;
    std::string password;
    UserProfile profile;
public:
    User(int id, std::string username, std::string password, UserProfile profile);
    virtual ~User() = default;

    virtual void help() const = 0;
    virtual UserRole getRole() const = 0;

    int getId() const;
    const std::string& getUsername() const;
    bool checkPassword(const std::string& pw) const;
    const std::string& getPasswordRaw() const;
    UserProfile& getProfile();
    const UserProfile& getProfile() const;
};


