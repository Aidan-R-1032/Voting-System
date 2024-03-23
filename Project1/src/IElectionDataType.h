#ifndef IELECTIONDATATYPE_H_
#define IELECTIONDATATYPE_H_

#include "Candidate.h" 
#include "Party.h"

#include <vector>

/**
 * @class IElectionDataType
 * @brief represents an election in a politcal system
 */
class IElectionDataType {
 public:
  /**
   * @brief Determines the winners of an election
   * @return vector containing Candidate objects that represent winners
   */
  virtual std::vector<Candidate> calculateWinners() {
    return std::vector<Candidate>();
  }
  /**
   * @brief Writes the audit file containing for this election
   */
  void generateAuditFile() {}
  /**
   * @brief determines which of two candidates wins in the event of a tie
   * @param candidate1 the first candidate participating
   * @param candidate2 the second candidate participating
   * @return 1 if candidate1 wins, 0 if candidate2 wins
   */
  int tieBreaker(Candidate candidate1, Candidate candidate2) {}
  /**
   * @brief returns the number of seats up for election
   * @return the number of seats up for election
   */
  int getNumSeats() { return numSeats; }
  /**
   * @brief alters the number of seats up for election
   * @param s the new number of seats up for electoin
   */
  void setNumSeats(int s) { numSeats = s; }
  /**
   * @brief gets the number of candidates participating in this election
   * @return the number of candidates participating in the election
   */
  int getNumCandidates() { return numCandidates; }
  /**
   * @brief gets the number of parties participating in this election
   * @return the number of parties participating in the election
   */
  int getNumParties() { return numParties; }
  /**
   * @brief adds a party to the election, no two parties can have the same name
   */
  void addParty(Party p) {
    bool ok = true;
    for (Party party : parties) {
      if (party.getName().compare(p.getName()) == 0) {
        ok = false;
      }
    }
    if (ok) {
      parties.push_back(p);
      numParties += 1;
    }
  }
  /**
   * @brief adds a candidate to the election
   */
  void addCandidate(Candidate c) {
    for (Party party : parties) {
      if (party.getName().compare(c.getName()) == 0) {
        party.addCandidate(c);
        break;
      }
    }
    candidates.push_back(c);
    parties[0].addCandidate(c);
  }

  std::vector<Party> getParties(){return parties;}


 protected:
  int numSeats = 0;
  int numBallots = 0;
  int numCandidates = 0;
  int numParties = 1;
  std::vector<Party> parties = {Party("Independents")};
  std::vector<Candidate> candidates = {};
};

#endif  // IELECTIONDATATYPE_H_
