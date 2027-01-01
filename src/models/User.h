#pragma once

#include <string>

enum class Role {
    ORGANIZER,
    TEAM_MANAGER,
    REFEREE
};

enum class UserStatus {
    PENDING,
    APPROVED,
    REJECTED
};

// An account. Users log in with their ID only; there are no passwords (NFR-13).
class User {
public:
    User(const std::string& id, const std::string& name, Role role, UserStatus status);

    void setStatus(UserStatus status);

    std::string getId() const;
    std::string getName() const;
    Role getRole() const;
    UserStatus getStatus() const;

private:
    std::string id;
    std::string name;
    Role role;
    UserStatus status;
};
