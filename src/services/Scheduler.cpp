#include "Scheduler.h"

#include <stdexcept>

#include "../models/League.h"
#include "../models/Match.h"
#include "../models/Referee.h"
#include "../models/Team.h"
#include "../models/Venue.h"

std::vector<Match*> Scheduler::generate(League* league) {
    // TODO
    throw std::logic_error("Scheduler::generate() is not written yet");
}

void Scheduler::checkReady(const League* league) {
    // TODO
    throw std::logic_error("Scheduler::checkReady() is not written yet");
}

std::vector<Match*> Scheduler::placeMatches(const League* league) {
    // TODO
    throw std::logic_error("Scheduler::placeMatches() is not written yet");
}

bool Scheduler::canPlay(const Team* team, const Date& date,
                        const std::vector<Match*>& placed, int minRestDays) {
    // TODO
    throw std::logic_error("Scheduler::canPlay() is not written yet");
}

void Scheduler::assignReferees(const std::vector<Match*>& matches,
                               const std::vector<Referee*>& referees) {
    // TODO
    throw std::logic_error("Scheduler::assignReferees() is not written yet");
}
