/**
File Name: OPL.cc
Description: Header file for calculating winners usingOPL
Author: Aidan Ruiz
*/

#ifndef OPL_H_
#define OPL_H_

#include "IElectionDataType.h"
#include <string>
#include <vector>

/**
 * @brief Class representing the Open Party List method for election.
 */
class OPL : public IElectionDataType {
 public:
  OPL() { this->electionType = "OPL"; }
  /**
   * @brief Decides the winners of an election using open party list method.
   * @param no parameters needed.
   * @return Vector containing Cnadidate objects that represents winners.
   * @throws ExceptionType | There are no ExceptionType when an exception is
   * thrown.
   */

  std::vector<Candidate*> calculateWinners() override;

  /**
   * @brief Sorts the Candidates based off of the votes of each Candidate.
   * @return no return value, this is a void function.
   * @throws ExceptionType | There are no ExceptionType when an exception is
   * thrown.
   */

  void sortCandidatesByVotes();

  void readMultipleFiles(std::vector<std::string> filenames);
    std::string checkHeaders(std::vector<std::string> filenames);

};

#endif