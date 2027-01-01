#include "User.h"

User::User(const std::string& id, const std::string& name, Role role, UserStatus status)
    : id(id), name(name), role(role), status(status) {}

void User::setStatus(UserStatus status) {
    this->status = status;
}

std::string User::getId() const {
    return id;
}

std::string User::getName() const {
    return name;
}

Role User::getRole() const {
    return role;
}

UserStatus User::getStatus() const {
    return status;
}
