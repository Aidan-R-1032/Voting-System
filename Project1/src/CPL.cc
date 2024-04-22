/**
File Name: CPL.cc
Description: Calculates winners using CPL
Author: Aidan Ruiz
*/

#include "CPL.h"

#include <algorithm>
#include <utility>

#include "Party.h"

// Algorithm 3 --> calculate the winners (CPL::calculateWinners)

std::vector<Candidate*> CPL::calculateWinners() {
  allocatePartySeats();
  std::vector<Candidate*> winners = {};
  for (Party* p : parties) {
    p->sortCandidatesByRank();  // orders candidates by their party rank
    for (int i = 0; i < p->getSeats(); i++) {
      winners.push_back(p->getCandidates()[i]);  // selects winners from the
                                                 // party (if applicable)
    }
  }
  generateAuditFile("CPL", winners);
  return winners;
}