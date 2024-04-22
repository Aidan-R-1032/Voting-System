/**
File Name: CPL.cc
Description: Header file for calculating winners using MPO
Author: Aidan Ruiz
*/


#ifndef MPO_H_
#define MPO_H_

#include <string>
#include <vector>

#include "Candidate.h"
#include "OPL.h"
#include "Party.h"

/**
 * @brief Class representing the Multiple Popularity Only List method for election.
 */
class MPO : public OPL {
 public:
  MPO() { this->electionType = "MPO"; }
  void readMultipleFiles(std::vector<std::string> filenames) override;
  std::string checkHeaders(std::vector<std::string> filenames);

};

#en/**
File Name: CPL.cc
Description: Header file for calculating winners using MPO
Author: Aidan Ruiz
*/


#ifndef MPO_H_
#define MPO_H_

#include <string>
#include <vector>

#include "Candidate.h"
#include "OPL.h"
#include "Party.h"

/**
 * @brief Class representing the Multiple Popularity Only List method for election.
 */
class MPO : public OPL {
 public:
  MPO() { this->electionType = "MPO"; }
  std::string checkHeaders(std::vector<std::string> filenames);
  void readMultipleFiles(std::vector<std::string> filenames) override;
};

#en