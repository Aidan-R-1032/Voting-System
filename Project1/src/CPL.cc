#include "CPL.h"

#include <algorithm>
#include <utility>

// Algorithm 3 --> calculate the winners (CPL::calculateWinners)

bool compareRemainders(std::pair<Party*, int>& p1, std::pair<Party*, int>& p2) {
  return p1.second < p2.second;
}

void CPL::allocatePartySeats() {
  std::vector<std::pair<Party*, int>> remainders;  // holds the remainder needed for second allocation
  int remainingSeats = numSeats;        // number of seats to be distributed
  int divider = numBallots / numSeats;  // used for first allocation of seats
  for (Party& p : parties) {
    p.setSeats((p.getVotes() / divider));  // first allocation of seats
    remainingSeats -= (p.getVotes()/divider);
    int remainder =  p.getVotes() % divider;
    remainders.push_back(std::make_pair(&p, remainder));
    // [p.getPartyKey()] = p, p.getVotes() % divider;
  }
  std::sort(remainders.begin(), remainders.end(), compareRemainders);
  while (remainingSeats > 0 && !remainders.empty()) {
    Party* partyWithLargestRemainder = remainders.back().first;// party with greatest remainder
        partyWithLargestRemainder->setSeats(partyWithLargestRemainder->getSeats() + 1);
        remainders.pop_back();
        remainingSeats--;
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