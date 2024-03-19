#include "OPL.h"

//Algorithm 1: SortCandidatesByVotes

void OPL::sortCandidatesByVotes(std::vector<Candidate>& candidates) {
  for (int i = 0; i < candidates.size(); i++) {
    for (int j = i + 1; j < candidates.size(); j++) {
      if (candidates[i].getVotes() < candidates[j].getVotes()) {
        std::swap(candidates[i], candidates[j]);
      } else if (candidates[i].getVotes() == candidates[j].getVotes()) {
        if (tieBreaker(candidates[j], candidates[i]) == 1) {
          std::swap(candidates[i], candidates[j]);
        }
      }
    }
  }
}

// Algorithm 2: OPL Calculate the winners (calculateWinners)

std::vector<Candidate> OPL::calculateWinners() {
  std::vector<Candidate> winners;
  sortCandidatesByVotes(candidates);
  for (int i = 0; i < getNumSeats(); i++) {
    winners.push_back(candidates[i]);
  }
  return winners; 
}