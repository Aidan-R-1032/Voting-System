#include "Candidate.h"

Candidate::Candidate(std::string party, std::string name, int ranking) {
  this->name = name;
  this->party = party;
  this->ranking = ranking;
  this->votes = 0; //Default value to be 0. 
  this->coinTossResult = -1;
}

std::string Candidate::getParty() {
  return this->party; 
}

std::string Candidate::getName() {
  return this->name;
}

int Candidate::getPartyRank() {
  return this->ranking;
}

int Candidate::getVotes() {
  return this->votes;
}

void Candidate::setVotes(int numberOfVotes) {
  this->votes = numberOfVotes;
}

