#ifndef OPL_H_
#define OPL_H_

#include "IElectionDataType.h"

/**
* @class Class Type OPL or Open Party List
* @brief represents an Open Party List Voting System. 
*/

class OPL : public IElectionDataType {
  public: 
  /**
  * @brief Decides the winners of an election using open party list method. 
  * @param no parameters needed.
  * @return Vector containing Cnadidate objects that represents winners.
  * @throws ExceptionType | There are no ExceptionType when an exception is thrown.  
  */

  std::vector<Candidate> calculateWinners() override {
    std::vector<Candidate> winners;
  sortCandidatesByVotes(candidates);
  for (int i = 0; i < getNumSeats(); i++) {
    winners.push_back(candidates[i]);
  }
  return winners; 
  }

  /**
  * @brief Sorts the Candidates based off of the votes of each Candidate.
  * @return no return value, this is a void function. 
  * @param std::vector<Candidate>& candidates
  * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
  */

  void sortCandidatesByVotes(std::vector<Candidate>& candidates) {
  }

};

#endif 