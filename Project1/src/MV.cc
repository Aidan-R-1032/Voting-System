#include "MV.h"

#include <string.h>

#include <algorithm>
#include <utility>

void MV::readMultipleFiles(std::vector<std::string> filenames) {
  std::string compiledFileInfo = checkHeaders(filenames);
  if (compiledFileInfo == "") {
    std::cout << "aborting data collection from files due to header mismatch"
              << std::endl;
    return;
  }
  std::istringstream cfiBuffer(compiledFileInfo);
  std::string headerInfo = "";
  std::string ballotsString = "";
  if (!std::getline(cfiBuffer, headerInfo, ';')) {
    std::cout << "Error reading header information" << std::endl;
  }
  if (!std::getline(cfiBuffer, ballotsString, ';')) {
    std::cout << "Error reading ballot information" << std::endl;
  }
  std::istringstream headerBuffer(headerInfo);  // separates header information
  std::vector<std::string> headerLines =
      {};  // holds the individual lines of the header
  std::string line = "";
  while (std::getline(headerBuffer, line)) {
    headerLines.push_back(line);
  }
  if (!headerBuffer.eof()) {
    std::cout << "Error reading header lines" << std::endl;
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
      std::cout << "Error opening file: " << filenames[i] << std::endl;
    }
    std::string ballot = "";
    for (int j = 0; j < 5; j++) {
      std::getline(rfile, ballot);
    }
    for (int j = 0; j < ballotsPerFile[i]; j++) {
      std::getline(rfile, ballot);
      if (!rfile) {
        std::cout << "Error reading file: " << filenames[i] << std::endl;
      }
      char* ballotCharPtr = new char[ballot.length() + 1];
      strcpy(ballotCharPtr, ballot.c_str());
      std::vector<int> voteIndices = {};
      int candidateIndex = 0;
      for (int i = 0; i < ballot.length(); i++) {
        if (ballotCharPtr[i] == '1') {
          voteIndices.push_back(candidateIndex);
        } else {
          candidateIndex++;
        }
      }
      if (voteIndices.size() > numSeats) {
        std::cout << "Ballot has more votes than seats! Throwing it out!"
                  << std::endl;
      } else {
        for (int i : voteIndices) {
          addCandidateVote(i);
        }
      }
    }
    rfile.close();
    this->numBallots += ballotsPerFile[i];
  }
}