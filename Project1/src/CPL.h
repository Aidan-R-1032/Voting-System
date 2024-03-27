/**
File Name: Candidate.cc
Description:
Author:
*/

#ifndef CPL_H_
#define CPL_H_

#include <string>
#include <vector>

#include "Candidate.h"
#include "IElectionDataType.h"
#include "Party.h"

/**
 * @brief Class representing the Closed Party List method for election.
 */
class CPL : public IElectionDataType {
 public:
  /**
   * @brief Traverses and determines the winners of an election based on using
   * the Closed Party List Method.
   * @param no parameters
   * @return Returns a Vector that contains the Candidate Objects representing
   * the winners.
   * @throws ExceptionType | There are no ExceptionType when an exception is
   * thrown.
   */

  std::vector<Candidate*> calculateWinners() override;
};

#endif