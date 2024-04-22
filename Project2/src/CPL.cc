/**
File Name: CPL.cc
Description: Calculates winners using CPL
Author: Aidan Ruiz
*/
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
  if (filenames.empty()) {
    std::cout << "No filenames provided" << std::endl;
    return "";
  }


  std::string prevFileHeader = "";
  std::string ballotsString = "";  // integers separated by newlines that correspond to the number of 
  // ballots for each file


  for (int i = 0; i < filenames.size(); i++) {
    std::string fileHeader = "";
    std::string line;  // a single line from the file
    std::ifstream rfile;

    rfile.open(filenames[i]);  // file that is being read from
    if (!rfile.is_open()) {
      std::cout << "Failed to open file: " << filenames[i] << std::endl;
      //Error Handling needed
      continue; //Skips to the next file to check. 
    }

    std::string electionType;

    if (!std::getline(rfile, electionType)) {
      //Failed to read the Election Type.
      rfile.close();
      std::cout << "Failed to read election type" << std::endl;
      return "";
    }

    if (electionType != "CPL") {  // confirm that the election is CPL
      rfile.close();
      std::cout << "incorrect election format" << std::endl;
      return "";
    }

    if (!std::getline(rfile, line)) {
      //Failed to read the number of seats
      rfile.close();
      std::cout << "Failed to read number of seats" << std::endl;
      return "";
    }
    fileHeader = fileHeader + line + "\n";  // number of seats on this line

    // skip this line (number of ballots) as its
    // different for each file
    if (!std::getline(rfile, line)) {
      //Failed to skip the line containing the number of ballots. 
      rfile.close();
      std::cout << "Failed to skip line (number of ballots)" << std::endl;
      return "";
    }

    ballotsString = ballotsString + line + "\n";

    int fileNumParties = 0; // number of parties on this line, needed for loop 
    if (!std::getline(rfile,line)) { 
      //Failed to read the number of parties
      rfile.close();
      std::cout << "Failed to read number of parties" << std::endl;
    } 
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

    if (!std::getline(cfiBuffer, header, ';') || 
    !std::getline(cfiBuffer, ballotCounts, ';')) {
      std::cout << "Failed to read header or ballot counts" << std::endl;
      return;
    }

    std::istringstream headerBuffer(
        header);  // used to separate the header line by line
    std::vector<std::string> lines;
    std::string line;
    while (std::getline(headerBuffer, line)) {
      lines.push_back(line);
    }

    if (lines.size() < 2) {
      std::cout << "Invalid header format" << std::endl;
      return;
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

      if (!std::getline(buffer, partyName, ',')) {
        std::cout << "Failed to read part name" << std::endl;
        return;
      }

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
      std::ifstream rfile(filenames[i]);
      if (!rfile.is_open()) {
        std::cout << "Failed to open file: " << filenames[i] << std::endl;
        return;
      }  // file that is being read from


      std::string ballot = "";
      for (int j = 0; j < 4 + numParties;
           j++) {  // skip over the header information
        if (!std::getline(rfile, ballot)) {
          std::cout << "Failed to read ballot" << std::endl;
          return;
        }
      }

      for (int j = 0; j < ballotsPerFile[i]; j++) {  // processes ballots
        if (!std::getline(rfile, ballot)) {
          std::cout << "Failed to read ballot" << std::endl;
          return;
        }          
        
        
        // 1 ballot / line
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