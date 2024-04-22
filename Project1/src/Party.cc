/**
File Name: Party.cc
Description: Party object creation
Author: Aidan Ruiz
*/

#include "Party.h"

#include <algorithm>

Party::Party(std::string name) {
  this->name = name;
  static int currentKey = 0;
  key = currentKey;
  currentKey++;
}
std::vector<Candidate*> Party::getCandidates() { return this->candidates; }

std::string Party::getName() { return this->name; }

void Party::addCandidate(Candidate* c) { this->candidates.push_back(c); }
void Party::setSecondAlloc(int s) { this->secondAlloc = s; }
void Party::setFirstAlloc(int s) { this->firstAlloc = s; }
void Party::setRemainder(int r) { this->remainder = r; }

int Party::getFirstAlloc() { return secondAlloc; }
int Party::getSecondAlloc() { return firstAlloc; }
int Party::getRemainder() { return remainder; }

int Party::getVotes() { return this->votes; }

int Party::getSeats() { return this->seats; }

void Party::setSeats(int numberOfSeats) { this->seats = numberOfSeats; }

void Party::setVotes(int numberOfVotes) { this->votes = numberOfVotes; }

bool compareCandidates(Candidate* c1, Candidate* c2) {
  return c1->getPartyRank() < c2->getPartyRank();
}

void Party::sortCandidatesByRank() {
  std::sort(candidates.begin(), candidates.end(), compareCandidates);
}
