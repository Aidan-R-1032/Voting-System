#ifndef CANDIDATE_H_
#define CANDIDATE_H_

#include <iostream>
#include <string>
#include <vector>

/**
 * @class Candidate
 * @brief represents a candidate in a election who may or may not belong to a
 * party
 */
class Candidate {
 public:
  /**
   * @brief Constructor for a party object
   * @param name the name of the candidate
   * @param party the party that the candidate is a member of
   * @param ranking the candidates rank within their party
   */
  Candidate(std::string name, std::string party, int ranking) {
    name = name;
    party = party;
    ranking = ranking;
  }
  /**
   * @brief gets the name of the candidate
   * @return string representing the name of the candidate
  */
  std::string getName() { return name; }
  /**
   * @brief gets the associated party of the candidate
   * @return string representing the party name
  */
  std::string getParty() { return party; }
  /**
   * @brief gets the candidates party rank
   * @return the party rank of the candidate
  */
  int getPartyRank() { return ranking; }
  /**
   * @brief gets the number of votes the candidate has received
   * @return the number of votes the candidate has received
  */
  int getVotes() { return votes; }
  /**
   * @brief alters the number of votes the candidate has received
   * @param v the number to set the vote tally to
  */
  int setVotes(int v) { votes = v; }

 private:
  std::string name;
  std::string party;
  int ranking;
  int votes = 0;
};

#endif  // CANDIDATE_H_
