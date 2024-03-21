#ifndef CPL_H_
#define CPL_H_

#include "IElectionDataType.h"
#include <vector>
#include <string>
#include <Party.h>
#include <Candidate.h>

/**
* @class Type Class CPL or Closed-Party List
* @brief Represents a Closed-Party List Voting System
* @return No Return Value
* @param no Parameters
* @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
*/

class CPL : public IElectionDataType {
  public:
  /**
  * @brief Traverses and determines the winners of an election based on using the Closed Party List Method. 
  * @param no parameters
  * @return Returns a Vector that contains the Candidate Objects representing the winners. 
  * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
  */

  std::vector<Candidate> calculateWinners() override {
  }

  /**
  * @brief Allocates seats to parties based on the largest remainder method
  * @param no parameters needed.
  * @return None because it is a void function. 
  * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
  */
  void allocatePartySeats() {
  }

};

#endif