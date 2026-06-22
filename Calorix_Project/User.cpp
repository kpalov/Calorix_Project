#include "User.h"

User::User(int id, std::string username, std::string password, UserProfile profile)
    : userId(id), username(std::move(username)),
    password(std::move(password)), profile(std::move(profile)) {
}

int User::getId() const { return userId; }
const std::string& User::getUsername() const { return username; }
const std::string& User::getPasswordRaw() const { return password; }
UserProfile& User::getProfile() { return profile; }
const UserProfile& User::getProfile() const { return profile; }

bool User::checkPassword(const std::string& pw) const { return password == pw; }