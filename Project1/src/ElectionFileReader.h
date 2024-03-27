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
  void readFile(std::string filename);
  /**
   * @brief gets the winners of the election from the data provide by the csv
   * @return the list of candidates that won seats
   */
  std::vector<Candidate*> getWinners();

  std::string getAuditFileFromElection();
  std::string getSourceFileFromElection();

 protected:
  IElectionDataType* ed;
};

#endif  // ELECTIONFILEREADER_H_
