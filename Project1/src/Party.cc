#include "Party.h"


std::vector<Candidate> Party::getCandidates() {
  return this->candidates;
}

std::string Party::getName() {
  return this->name;
}

void Party::addCandidate(candidate c) {
  this->candidates.push_back(c);
}

int Party::getVotes() {
  return this->votes;
}

int Party::getSeats() {
  return this->seats;
}

void Party::setSeats(int numberOfSeats) {
  this->seats = numberOfSeats;
}

void Party::setVotes(int numberOfVotes) {
  this->votes = numberOfVotes;
}

void Party::addVoteToCandidate(Candidate& candidate) {
  for (Candidate& c : candidates) {
    if (c.getName() == candate.getName()) {
      c.votes += 1;
      break;
    }
  }
}

