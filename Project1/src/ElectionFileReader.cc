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

void ElectionFileReader::readFile(std::vector<std::string> filename) {
  // std::string line;              // a single line from the file
  // std::ifstream file(filename);  // file that is being read from

  // std::string electionType;  // OPL or CPL
  // std::getline(file, electionType);
  // int numSeats;  // number of seats
  // std::getline(file, line);
  // numSeats = std::stoi(line);
  // int numBallots;  // number of ballots
  // std::getline(file, line);
  // numBallots = std::stoi(line);
  // int numCandidates = 0;  // needed for first OPL loop
  // int numParties = 0;     // needed for first CPL loop
  // if (electionType == "OPL") {
  //   ed = new OPL();
  //   ed->setSourceFile(filename);
  //   ed->setNumSeats(numSeats);
  //   ed->setNumBallots(numBallots);

  //   std::getline(file, line);
  //   numCandidates = std::stoi(line);
  //   std::string lastPartyName =
  //       "";  // used to see if a new party needs to be made
  //   for (int i = 0; i < numCandidates; i++) {
  //     std::string partyName;
  //     std::string candidateName;
  //     std::getline(file, line);
  //     std::istringstream iss(
  //         line);  // buffer for the line of party, candidate pairings
  //     std::getline(iss, partyName, ',');
  //     std::getline(iss, candidateName, ',');

  //     if (partyName !=
  //         lastPartyName) {  // create a new party and add it to the list
  //       Party* newParty = new Party(partyName);
  //       ed->addParty(newParty);
  //       lastPartyName = partyName;
  //       numParties++;
  //     }
  //     Candidate* newCandidate = new Candidate(candidateName, partyName, 0);
  //     ed->addCandidate(newCandidate);
  //   }

  //   for (int i = 0; i < numBallots; i++) {
  //     std::getline(file, line);
  //     std::istringstream iss(line);
  //     std::string column;
  //     std::getline(iss, column, ',');
  //     int candidateIndex = 0;
  //     while (column != "1") {
  //       std::getline(iss, column, ',');
  //       candidateIndex++;
  //     }
  //     ed->addCandidateVote(
  //         candidateIndex);  // adds a vote to candidate at this index
  //     std::string candidateParty = ed->candidateAt(candidateIndex)->getParty();
  //     for (int j = 0; j < numParties; j++) {
  //       if (ed->partyAt(j)->getName() == candidateParty) {
  //         ed->addPartyVote(
  //             j);  // adds a vote to a party if the candidate belongs to them
  //         break;
  //       }
  //     }
  //   }
  // } else if (electionType == "CPL") {
  //   ed = new CPL();
  //   ed->setSourceFile(filename);
  //   ed->setNumSeats(numSeats);
  //   ed->setNumBallots(numBallots);
  //   std::getline(file, line);
  //   numParties = std::stoi(line);
  //   for (int i = 0; i < numParties; i++) {
  //     std::string partyName;
  //     std::string candidateName;
  //     std::getline(file, line);
  //     std::istringstream iss(
  //         line);  // buffer for party, candidate1, candidate2, ..., candidateN
  //     std::getline(iss, partyName, ',');
  //     int rank = 1;
  //     Party* newParty = new Party(partyName);
  //     ed->addParty(newParty);
  //     while (std::getline(iss, candidateName,
  //                         ',')) {  // stores a new candidateName so long as not
  //                                  // at the end of buffer
  //       Candidate* newCandidate = new Candidate(candidateName, partyName, rank);
  //       ed->addCandidate(newCandidate);
  //       numCandidates++;
  //       rank++;  // candidates are organized by rank
  //     }
  //   }
  //   for (int i = 0; i < numBallots; i++) {
  //     std::getline(file, line);
  //     std::istringstream iss(line);
  //     std::string column;
  //     std::getline(iss, column, ',');
  //     int partyIndex = 0;
  //     while (column != "1") {
  //       std::getline(iss, column, ',');
  //       partyIndex++;
  //     }
  //     ed->addPartyVote(partyIndex);  // only parties receive votes
  //   }
  // }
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