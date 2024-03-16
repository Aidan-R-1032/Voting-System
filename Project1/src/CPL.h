#ifndef CPL_H_
#define CPL_H_

#include "IElectionDataType.h"

/**
* @class Type Class CPL or Closed-Party List
* @brief Represents a Closed-Party List Voting System
*/

class CPL : public IElectionDataType {
  public:
  /**
  * @brief Traverses and determines the winners of an election based on using the Closed Party List Method. 
  * @return Returns a Vector that contains the Candidate Objects representing the winners. 
  */

  std::vector<Candidate> calculateWinners() override {
  }

  /**
  * @brief Allocates seats to parties based on the largest remainder method
  * @return None because it is a void function. 
  */
  void allocatePartySeats() {
  }

};

#endif