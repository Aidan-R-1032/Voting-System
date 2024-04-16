/**
File Name: CPL.cc
Description: Calculates winners using CPL
Author: Aidan Ruiz
*/
// Testing 123 to see if my push works. 123 123 123 123 
#include "CPL.h"

#include <algorithm>
#include <utility>

#include "Party.h"

// Algorithm 3 --> calculate the winners (CPL::calculateWinners)

std::vector<Candidate*> CPL::calculateWinners() {
  if (parties.size() == 0) {
    std::cout << "no parties were entered - impossible to get winner"
              << std::endl;
    return {};
  }
  allocatePartySeats();
  std::vector<Candidate*> winners = {};
  for (Party* p : parties) {
    p->sortCandidatesByRank();  // orders candidates by their party rank
    for (int i = 0; i < p->getSeats(); i++) {
      winners.push_back(p->getCandidates()[i]);  // selects winners from the
                                                 // party (if applicable)
    }
  }
  generateAuditFile(winners);
  return winners;
}

std::string CPL::checkHeaders(const std::vector<std::string> filenames) {
  std::string prevFileHeader = "";
  std::string ballotsString =
      "";  // integers separated by newlines that correspond to the number of
           // ballots for each file
  for (int i = 0; i < filenames.size(); i++) {
    std::string fileHeader = "";

    std::string line;  // a single line from the file
    std::ifstream rfile;
    rfile.open(filenames[i]);  // file that is being read from
    std::string electionType;
    std::getline(rfile, electionType);

    if (electionType != "CPL") {  // confirm that the election is CPL
      rfile.close();
      std::cout << "incorrect election format" << std::endl;
      return "";
    }

    std::getline(rfile, line);
    fileHeader = fileHeader + line + "\n";  // number of seats on this line
    std::getline(rfile, line);  // skip this line (number of ballots) as its
                                // different for each file
    ballotsString = ballotsString + line + "\n";

    int fileNumParties = 0;
    std::getline(rfile,
                 line);  // number of parties on this line, needed for loop
    fileHeader = fileHeader + line + "\n";
    fileNumParties = std::stoi(line);

    for (int i = 0; i < fileNumParties; i++) {
      std::getline(rfile, line);
      fileHeader = fileHeader + line + "\n";
    }

    rfile.close();
    if (i != 0) {  // exclude comparing the first files
      if (fileHeader != prevFileHeader) {
        std::cout << "file headers do not match" << std::endl;
        return "";
      }
    }
    prevFileHeader = fileHeader;
  }
  std::string compiledFileInfo =
      prevFileHeader + ";" + ballotsString;  // contains the header information
                                             // and ballot counts for each file
  return compiledFileInfo;
}

void CPL::readMultipleFiles(std::vector<std::string> filenames) {
  std::string compiledFileInfo = checkHeaders(filenames);
  if (compiledFileInfo != "") {
    std::istringstream cfiBuffer(
        compiledFileInfo);  // used to separate header information from ballot
                            // counts
    std::string header = "";
    std::string ballotCounts = "";
    std::getline(cfiBuffer, header, ';');
    std::getline(cfiBuffer, ballotCounts, ';');

    std::istringstream headerBuffer(
        header);  // used to separate the header line by line
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(headerBuffer, line)) {
      lines.push_back(line);
    }

    numSeats = std::stoi(lines[0]);    // number of seats is always first
    numParties = std::stoi(lines[1]);  // number of parties is always second

    for (int i = 2; i < 2 + numParties;
         i++) {  // process the last header sections: the party and candidate
                 // information
      std::string partyName = "";
      std::string candidateName = "";
      std::istringstream buffer(lines[i]);  // buffer for party, candidate1,
                                            // candidate2, ..., candidateN

      std::getline(buffer, partyName, ',');
      Party* newParty = new Party(partyName);  // creates a new party
      int rank = 1;
      while (std::getline(
          buffer, candidateName,
          ',')) {  // adds a new candidate to the election and their party
        Candidate* newCandidate = new Candidate(candidateName, partyName, rank);
        candidates.push_back(newCandidate);
        newParty->addCandidate(newCandidate);
        this->numCandidates++;
        rank++;
      }
      parties.push_back(newParty);
    }

    std::istringstream bcBuffer(ballotCounts);
    std::string bcString = "";
    std::vector<int> ballotsPerFile = {};
    while (std::getline(
        bcBuffer, bcString,
        '\n')) {  // adds a new candidate to the election and their party
      ballotsPerFile.push_back(std::stoi(bcString));
    }
    for (int i = 0; i < filenames.size(); i++) {
      std::string line;
      std::ifstream rfile;
      rfile.open(filenames[i]);  // file that is being read from
      std::string ballot = "";
      for (int j = 0; j < 4 + numParties;
           j++) {  // skip over the header information
        std::getline(rfile, ballot);
      }
      for (int j = 0; j < ballotsPerFile[i]; j++) {  // processes ballots
        std::getline(rfile, ballot);                 // 1 ballot / line
        std::istringstream columnBuffer(
            ballot);  // multiple columns for each ballot
        std::string column = "";
        std::getline(columnBuffer, column, ',');
        int partyIndex = 0;
        while (column != "1") {  // search for column with a 1 in it
          std::getline(columnBuffer, column, ',');
          partyIndex++;
        }
        addPartyVote(partyIndex);
      }
      rfile.close();
      this->numBallots += ballotsPerFile[i];
    }
  }
}