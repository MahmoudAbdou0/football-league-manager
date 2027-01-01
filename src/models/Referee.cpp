#include "Referee.h"

#include <stdexcept>

#include "Match.h"

Referee::Referee(User* account) : account(account) {}

bool Referee::isFree(const Match* match) const {
    // TODO
    throw std::logic_error("Referee::isFree() is not written yet");
}

void Referee::assignTo(Match* match) {
    // TODO
    throw std::logic_error("Referee::assignTo() is not written yet");
}

std::vector<Match*> Referee::getMatches() const {
    return matches;
}

User* Referee::getAccount() const {
    return account;
}
