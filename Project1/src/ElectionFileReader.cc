/**
File Name: ElectionFileReader.cc
Description: Responsible for reading in the CSV and processing whether OPL or CPL
Author: Aidan
*/

#include "ElectionFileReader.h"

#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "CPL.h"
#include "OPL.h"
#include "MPO.h"

void ElectionFileReader::readFiles(std::vector<std::string> filenames) {
  if(filenames.size() != 0){
    std::string line;              // a single line from the file
    std::ifstream file;
    file.open(filenames[0]);  // file that is being read from
    std::string electionType;  // OPL or CPL
    std::getline(file, electionType);
    file.close();
    if (electionType == "OPL") {
      ed = new OPL();
      ed->readMultipleFiles(filenames);
      // ed = new OPL();
      // ed->setSourceFile(filename);
      // ed->setNumSeats(numSeats);
      // ed->setNumBallots(numBallots);

      // std::getline(file, line);
      // numCandidates = std::stoi(line);
      // std::string lastPartyName =
      //     "";  // used to see if a new party needs to be made
      // for (int i = 0; i < numCandidates; i++) {
      //   std::string partyName;
      //   std::string candidateName;
      //   std::getline(file, line);
      //   std::istringstream iss(
      //       line);  // buffer for the line of party, candidate pairings
      //   std::getline(iss, partyName, ',');
      //   std::getline(iss, candidateName, ',');

      //   if (partyName !=
      //       lastPartyName) {  // create a new party and add it to the list
      //     Party* newParty = new Party(partyName);
      //     ed->addParty(newParty);
      //     lastPartyName = partyName;
      //     numParties++;
      //   }
      //   Candidate* newCandidate = new Candidate(candidateName, partyName, 0);
      //   ed->addCandidate(newCandidate);
      // }

      // for (int i = 0; i < numBallots; i++) {
      //   std::getline(file, line);
      //   std::istringstream iss(line);
      //   std::string column;
      //   std::getline(iss, column, ',');
      //   int candidateIndex = 0;
      //   while (column != "1") {
      //     std::getline(iss, column, ',');
      //     candidateIndex++;
      //   }
      //   ed->addCandidateVote(
      //       candidateIndex);  // adds a vote to candidate at this index
      //   std::string candidateParty = ed->candidateAt(candidateIndex)->getParty();
      //   for (int j = 0; j < numParties; j++) {
      //     if (ed->partyAt(j)->getName() == candidateParty) {
      //       ed->addPartyVote(
      //           j);  // adds a vote to a party if the candidate belongs to them
      //       break;
      //     }
      //   }
      // }
    } else if (electionType == "CPL") {
      ed = new CPL();
      ed->readMultipleFiles(filenames);
    } else if (electionType == "MPO") {
      ed = new MPO();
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