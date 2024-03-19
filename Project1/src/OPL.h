#ifndef OPL_H_
#define OPL_H_

#include "IElectionDataType.h"

/**
* @class Class Type OPL or Open Party List
* @brief Represents an Open Party List Voting System. 
*/

class OPL : public IElectionDataType {
  public: 
  /**
  * @brief Decides the ineers of an election using open party list method. 
  * @return Vector containing Cnadidate objects that represents winners. 
  */

  std::vector<Candidate> calculateWinners() override {
  }

  /**
  * @brief Sorts the Candidates based off of the votes of each Candidate.
  */

  void sortCandidatesByVotes(std::vector<Candidate>& candidates) {
  }

};

#endif 