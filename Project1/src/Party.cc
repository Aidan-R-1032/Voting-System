#include "Party.h"
#include <algorithm>


std::vector<Candidate*> Party::getCandidates() {
  return this->candidates;
}

std::string Party::getName() {
  return this->name;
}

void Party::addCandidate(Candidate* c) {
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

bool compareCandidates(Candidate c1, Candidate c2) {
  return c1.getPartyRank() < c2.getPartyRank();
}

void Party::sortCandidatesByRank() {
  std::sort(candidates.begin(), candidates.end(), compareCandidates);
}

