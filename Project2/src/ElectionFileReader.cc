/**
File Name: ElectionFileReader.cc
Description: Responsible for reading in the CSV and processing whether OPL or
CPL Author: Aidan
*/

#include "ElectionFileReader.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "CPL.h"
#include "MPO.h"
#include "MV.h"
#include "OPL.h"

void ElectionFileReader::readFiles(std::vector<std::string> filenames) {
  if (filenames.size() != 0) {
    std::string line;  // a single line from the file
    std::ifstream file;
    file.open(filenames[0]);   // file that is being read from
    std::string electionType;  // OPL or CPL
    std::getline(file, electionType);
    file.close();
    std::cout << "EFR FILENAMES ARE: ";
for (const auto& filename : filenames) {
    std::cout << filename << " ";
}
std::cout << std::endl;
    if (electionType == "OPL") {
      ed = new OPL();
      ed->readMultipleFiles(filenames);
    } else if (electionType == "CPL") {
      ed = new CPL();
      ed->readMultipleFiles(filenames);
    } else if (electionType == "MPO") {
      ed = new MPO();
      ed->readMultipleFiles(filenames);
    } else if (electionType == "MV") {
      ed = new MV();
      ed->readMultipleFiles(filenames);
    }
  }
}

std::vector<Candidate*> ElectionFileReader::getWinners() {
  return ed->calculateWinners();
}
std::string ElectionFileReader::getAuditFileFromElection() {
  return ed->getAuditFile();
}
std::string ElectionFileReader::getSourceFileFromElection() {
  return ed->getSourceFile();
}