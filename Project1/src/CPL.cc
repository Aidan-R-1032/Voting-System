#include "CPL.h"

#include <algorithm>
#include <utility>

// Algorithm 3 --> calculate the winners (CPL::calculateWinners)

bool compareRemainders(std::pair<Party, int> p1, std::pair<Party, int> p2) {
  return p1.second < p2.second;
}

void CPL::allocatePartySeats() {
  std::vector<Party, int> remainders =
      {};  // holds the remainder needed for second allocation
  int remainingSeats = numSeats;        // number of seats to be distributed
  int divider = numBallots / numSeats;  // used for first allocation of seats
  for (Party p : parties) {
    p.setSeats(p.getVotes() / divider);  // first allocation of seats
    remainingSeats -= p.getVotes();
    remainders[p.getPartyKey()] = p, p.getVotes() % divider;
  }
  std::sort(remainders.begin(), remainders.end(), compareRemainders);
  while (remainingSeats > 0) {
    Party largestP = remainders.back().first;  // party with greatest remainder
    remainders.pop_back();
    largestP.setSeats(largestP.getSeats() + 1);  // second allocation of seats
    remainingSeats -= 1;
  }
}

std::vector<Candidate> CPL::calculateWinners() {
  allocatePartySeats();
  std::vector<Candidate> winners = {};
  for (Party p : parties) {
    p.sortCandidatesByRank();  // orders candidates by their party rank
    for (int i = 0; i < p.getSeats(); i++) {
      winners.push_back(p.getCandidates()[i]);  // selects winners from the
                                                // party (if applicable)
    }
  }
  generateAuditFile();
  return winners;
}