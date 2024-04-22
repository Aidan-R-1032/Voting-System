/**
File Name: OPL.cc
Description: Calculates winners usingOPL
Author: Aidan Ruiz
*/
#include "OPL.h"

#include <algorithm>
#include <utility>
#include <vector>

// Algorithm 1: SortCandidatesByVotes
// Pass by reference to sort the original vector
void OPL::sortCandidatesByVotes() {
  std::sort(candidates.begin(), candidates.end(),
            [this](Candidate* a, Candidate* b) {
              // Standard vote comparison
              if (a->getVotes() != b->getVotes()) {
                return a->getVotes() > b->getVotes();  // Descending order
              }
              // Handling tie with a deterministic approach
              return static_cast<bool>(
                  tieBreaker(a, b));  // Ensure tieBreaker is deterministic
            });
}

// Algorithm 2: OPL Calculate the winners (calculateWinners)

std::vector<Candidate*> OPL::calculateWinners() {
  if (candidates.size() == 0) {
    std::cout
        << "no candidates were entered - calculating winners is impossible"
        << std::endl;
    return {};
  }
  std::vector<Candidate*> winners = {};
  sortCandidatesByVotes();
  for (int i = 0; i < numSeats; i++) {
    winners.push_back(candidates[i]);
  }
    generateAuditFile(winners);

  return winners;
}

std::string OPL::checkHeaders(std::vector<std::string> filenames) {
  std::string prevFileHeader = "";
  std::string ballotsString =
      "";  // integers separated by newlines that correspond to the number of
           // ballots for each file
  for (int i = 0; i < filenames.size(); i++) {
    std::string fileHeader = "";

    std::string line;  // a single line from the file
    std::ifstream rfile;
    rfile.open(filenames[i]);  // file that is being read from
    if (!rfile.is_open()) {
      std::cout << "Failed to open file: " << filenames[i] << std::endl;
      continue; //Moves to the next file if failed to open previous file.
    }

    std::string electionType;
    if (!std::getline(rfile, electionType)) {
      std::cout << "Failed to read election type from file: " << filenames[i] << std::endl;
      rfile.close();
      continue; //Move to nexrt file
    }

    if (electionType != "OPL") {  // confirm that the election is CPL
      rfile.close();
      std::cout << "incorrect election format" << std::endl;
      return "";
    }

    std::getline(rfile, line);
    if (rfile.fail()) {
      std::cout << "Failed to read line from file." << std::endl;
      rfile.close();
    }

    fileHeader = fileHeader + line + "\n";  // number of seats on this line

    std::getline(rfile, line);  // skip this line (number of ballots) as its
                                // different for each file
                                if (rfile.fail()) {
                                  std::cout << "Failed to read line from file." << std::endl;
                                  rfile.close();
                                }

    ballotsString = ballotsString + line + "\n";

    int fileNumParties = 0;
    std::getline(rfile,
                 line);  // number of candidates on this line, needed for loop
    if (rfile.fail()) {
      std::cout << "Failed to read line from file." << std::endl;
      rfile.close();
    }

    fileHeader = fileHeader + line + "\n";
    fileNumParties = std::stoi(line);

    for (int i = 0; i < fileNumParties; i++) {
      std::getline(rfile, line);
      if (rfile.fail()) {
        std::cout << "Failed to read line from file." << std::endl;
        rfile.close();
      }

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

void OPL::readMultipleFiles(std::vector<std::string> filenames) {
  std::string compiledFileInfo = checkHeaders(filenames);
  if (compiledFileInfo != "") {
    std::stringstream cfiBuffer(compiledFileInfo);
    std::string header = "";
    std::string ballotCounts = "";
    if (!std::getline(cfiBuffer, header, ';')) {
      std::cout << "Failed to read header from comiled file info. " << std::endl;
    }        // extracts the header
    if (!std::getline(cfiBuffer, ballotCounts, ';')) {
      std::cout << "Failed to read ballot counts from comiled file info." << std::endl;
    }  // extracts the ballot counts

    std::istringstream headerBuffer(header);     // separates header information
    std::vector<std::string> lines =
        {};  // holds the individual lines of the header
    std::string line = "";
    while (std::getline(headerBuffer, line)) {
      lines.push_back(line);
    }
    numSeats = std::stoi(lines[0]);       // number of seats is always first
    numCandidates = std::stoi(lines[1]);  // number of candidates is next
    std::string lastPartyName =
        "";  // used to ensure no two parties have the same name
    for (int i = 2; i < 2 + numCandidates; i++) {
      std::string candidateName = "";
      std::string candidateParty = "";
      std::istringstream candidateBuffer(
          lines[i]);  // buffer holds canddiate,party pair
      if (!std::getline(candidateBuffer, candidateParty, ',')) {
        std::cout << "Failed to read candidate party from line " << i << std::endl;
      }
      if (!std::getline(candidateBuffer, candidateName, ',')) {
        std::cout << "Failed to read candidate name from line " << i << std::endl;
      }
      if (candidateParty != lastPartyName) {
        Party* newParty = new Party(candidateParty);
        this->addParty(newParty);
      }
      Candidate* newCandidate = new Candidate(candidateName, candidateParty, 0);
      for (Party* party : parties) {
        if (party->getName() == candidateParty) {
          party->addCandidate(newCandidate);
          candidates.push_back(newCandidate);
        }
      }
    }

    std::istringstream bcBuffer(ballotCounts);  // separates ballot information
    std::string bcString = "";
    std::vector<int> ballotsPerFile = {};
    while (std::getline(bcBuffer, bcString, '\n')) {
      ballotsPerFile.push_back(std::stoi(bcString));
    }
    for (int i = 0; i < filenames.size(); i++) {
      std::string line;
      std::ifstream rfile;
      rfile.open(filenames[i]);
      std::string ballot = "";
      for (int j = 0; j < 4 + numCandidates; j++) {
        if (!std::getline(rfile, ballot)) {
          std::cout << "Failed to read ballot from file " << filenames[i] << std::endl;
          rfile.close();
        }
      }
      for (int j = 0; j < ballotsPerFile[i]; j++) {
        if (!std::getline(rfile, ballot)) {
          std::cout << "Failed to read file of ballot" << filenames[i] << std::endl;
          rfile.close();
        }

        std::istringstream columnBuffer(ballot);
        std::string column = "";
        std::getline(columnBuffer, column, ',');
        int candidateIndex = 0;
        while (column != "1") {
          if (!std::getline(columnBuffer, column, ',')) {
            std::cout << "Failed to read column from ballot in file " << filenames[i] << std::endl;
            rfile.close();
          }
          candidateIndex++;
        }
        addCandidateVote(candidateIndex);
      }
      rfile.close();
      this->numBallots += ballotsPerFile[i];
    }
  }
}