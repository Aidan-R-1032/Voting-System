/**
File Name: OPL.cc
Description: Calculates winners usingOPL
Author: Aidan Ruiz
*/
#include "OPL.h"

#include <algorithm>
#include <utility>
#include <vector>

// Algorithm 1: SortCandidatesByVotes

// Pass by reference to sort the original vector
void OPL::sortCandidatesByVotes() {
  std::sort(candidates.begin(), candidates.end(),
            [this](Candidate* a, Candidate* b) {
              // Standard vote comparison
              if (a->getVotes() != b->getVotes()) {
                return a->getVotes() > b->getVotes();  // Descending order
              }
              // Handling tie with a deterministic approach
              return static_cast<bool>(
                  tieBreaker(a, b));  // Ensure tieBreaker is deterministic
            });
}

// Algorithm 2: OPL Calculate the winners (calculateWinners)

std::vector<Candidate*> OPL::calculateWinners() {
  std::vector<Candidate*> winners;
  sortCandidatesByVotes();
  for (int i = 0; i < numSeats; i++) {
    winners.push_back(candidates[i]);
  }
  generateAuditFile("OPL", winners);
  return winners;
}
