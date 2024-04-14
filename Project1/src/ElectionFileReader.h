/**
File Name: ElectionFileReader.cc
Description: Header file responsible for reading in the CSV and processing whether OPL or CPL
Author: Aidan
*/

#ifndef ELECTIONFILEREADER_H_
#define ELECTIONFILEREADER_H_

#include <iostream>
#include <string>
#include <vector>

#include "Candidate.h"
#include "IElectionDataType.h"

/**
 * @class ElectionFileReader
 * @brief the class that is responsible for translating a csv file to an
 * IElectionDataType
 */
class ElectionFileReader {
 public:
  /**
   * @brief takes in the name of a csv and stores data into IElectionDataType
   * object ed
   */
  void readFiles(std::vector<std::string> filenames);
  /**
   * @brief gets the winners of the election from the data provide by the csv
   * @return the list of candidates that won seats
   */
  std::vector<Candidate*> getWinners();
  /**
   * @brief gets audit file in the form of a string
   * @return returns the string audit file
   */
  std::string getAuditFileFromElection();
  /**
   * @brief gets source file path that was entered for processing
   * @return returns the input file full path
   */
  std::string getSourceFileFromElection();

 protected:
  IElectionDataType* ed;
};

#endif  // ELECTIONFILEREADER_H_
