#include "MPO.h"

#include <string.h>

#include <algorithm>
#include <utility>

#include "Party.h"

std::string MPO::checkHeaders(std::vector<std::string> filenames) {
  std::string prevFileHeader = "";
  std::string ballotsString = "";
  for (int i = 0; i < filenames.size(); i++) {
    std::string fileHeader = "";
    std::string line = "";  // a single line from the file
    std::ifstream rfile;    // buffer for file data
    rfile.open(filenames[i]);
    if (!rfile.is_open()) {
      std::cout << "Failed to open file: " << filenames[i] << std::endl;
      return "";
    }
    std::getline(rfile, line);
    if (line != "MPO") {
      std::cout << filenames[i] << " does not contain MPO keyword in header"
                << std::endl;
                rfile.close();
      return "";
    }
    for (int j = 0; j < 3; j++) {  // header is only on the first 4 lines
      std::getline(rfile, line);
      fileHeader = fileHeader + line + "\n";
    }
    if ((i != 0) && (prevFileHeader != fileHeader)) {
      std::cout << "MPO headers do not match" << std::endl;
      return "";
    }
    std::getline(rfile, line);  // this line has the number of ballots
    ballotsString = ballotsString + line + "\n";
    prevFileHeader = fileHeader;
    rfile.close();
  }
  std::string filesSummary = prevFileHeader + ";" + ballotsString;
  return filesSummary;
}

void MPO::readMultipleFiles(std::vector<std::string> filenames) {
  std::string compiledFileInfo = checkHeaders(filenames);
  if (compiledFileInfo == "") {
    std::cout << "aborting data collection from files due to header mismatch"
              << std::endl;
    return;
  }
  std::istringstream cfiBuffer(compiledFileInfo);
  std::string headerInfo = "";
  std::string ballotsString = "";

  if(!std::getline(cfiBuffer, headerInfo, ';')) {
    std::cout << "Failed to read header info" << std::endl;
    return;
  }

  if (!std::getline(cfiBuffer, ballotsString, ';')) {
    std::cout << "Failed to read ballot string" << std::endl;
    return;
  }
  std::istringstream headerBuffer(headerInfo);  // separates header information
  std::vector<std::string> headerLines =
      {};  // holds the individual lines of the header
  std::string line = "";
  while (std::getline(headerBuffer, line)) {
    headerLines.push_back(line);
  }
  numSeats = std::stoi(headerLines[0]);
  numCandidates = std::stoi(headerLines[1]);
  std::string candidatesStringInfo = headerLines[2];
  candidatesStringInfo = candidatesStringInfo.substr(
      1, candidatesStringInfo.length() - 2);  // trims leading [ and trailing ]

  char* editableBuffer = new char[candidatesStringInfo.length() +
                                  1];  // needed for tokenization of the string
  strcpy(editableBuffer, candidatesStringInfo.c_str());
  const char delimiters[] = "], [";
  char* token = strtok(editableBuffer, delimiters);
  int tracker = 0;
  std::vector<std::string> tokenizedNames = {};
  while (token != NULL) {
    std::string strToken(token);
    tokenizedNames.push_back(strToken);
    token = strtok(NULL, delimiters);
  }
  std::string lastParty = "";
  std::vector<Candidate*> newCandidates = {};
  for (int i = 0; i < numCandidates * 2; i = i + 2) {
    std::string candidateName = tokenizedNames[i];
    std::string candidateParty = tokenizedNames[i + 1];
    Candidate* newCandidate = new Candidate(candidateName, candidateParty, 1);
    if (candidateParty != lastParty) {
      Party* newParty = new Party(candidateParty);
      parties.push_back(newParty);
      numParties++;
    }
    newCandidates.push_back(newCandidate);
    lastParty = candidateParty;
  }
  for (Candidate* c : newCandidates) {
    for (Party* party : parties) {
      if (party->getName() == c->getParty()) {
        party->addCandidate(c);
        candidates.push_back(c);
      }
    }
  }
  std::istringstream bcBuffer(ballotsString);  // separates ballot information
    std::string bcString = "";
    std::vector<int> ballotsPerFile = {};
    while (std::getline(bcBuffer, bcString, '\n')) {
      ballotsPerFile.push_back(std::stoi(bcString));
    }
    for (int i = 0; i < filenames.size(); i++) {
      std::string line;
      std::ifstream rfile;
      rfile.open(filenames[i]);
      if (!rfile.is_open()) {
        std::cout << "Failed to open file: " << filenames[i] << std::endl;
        return;
      }
      std::string ballot = "";
      for (int j = 0; j < 5; j++) {
        if (!std::getline(rfile, ballot)) {
          std::cout << "Failed to read ballot from file: " << filenames[i] << std::endl;
          rfile.close();
          return;
        }
      }
      for (int j = 0; j < ballotsPerFile[i]; j++) {
        std::getline(rfile, ballot);
        std::istringstream columnBuffer(ballot);
        std::string column = "";
        std::getline(columnBuffer, column, ',');
        int candidateIndex = 0;
        while (column != "1") {
          if (!std::getline(columnBuffer, column, ',')) {
            std::cout << "Error: Could not get column" << std::endl;
            break;
          }
          candidateIndex++;
        }
        addCandidateVote(candidateIndex);
      }
      rfile.close();
      this->numBallots += ballotsPerFile[i];
    }
    std::vector<Candidate*> winners = {};
  sortCandidatesByVotes();
  for (int i = 0; i < numSeats; i++) {
    winners.push_back(candidates[i]);
  }
    generateAuditFile(winners);
}


