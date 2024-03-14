#ifndef PARTY_H_
#define PARTY_H_

#include <Candidate.h>

#include <iostream>
#include <string>
#include <vector>

/**
 * @class Party
 * @brief represents an party in a politcal system that can participate in an
 * election
 */
class Party {
 public:
  /**
   * @brief Constructor for a party object
   * @param name the name of the party
   */
  Party(std::string name) { name = name; }
  /**
  * @brief gets the name of the party
  */
  std::string getName() { return name; }
  /**
   * @brief gets the candidates who are members of this party
   * @return std::string<Candidate> that represents a list of the candidates
   */
  std::vector<Candidate> getCandidates() { return this->candidates; }
  /**
   * @brief adds a candidate to the party
   */
  void addCandidate(Candidate c) { candidates.push_back(c); }
  /**
   * @brief gets the number of votes this party has received
   * @return the number of votes this party has received
   */
  int getVotes() { return votes; }
  /**
   * @brief alters the number of votes that this party has received
   * @param v the new number of votes
   */
  void setVotes(int v) { votes = v; }
  /**
   * @brief gets the number of seats that the party has won
   */
  int getSeats() { return seats; }
  /**
   * @brief alters the number of seats that the party has won
   * @param s the new number of seats
   */
  void setSeats(int s) { seats = s; }

 private:
  std::string name;
  std::vector<Candidate> candidates;
  int votes;
  int seats;
};

#endif  // PARTY_H_
