/**
File Name: terminalUI.cc
Description: Terminal UI for Voting System that allows user to enter ballot file, calculate results and display them
Author: Elvedin Handzic
*/

#include "terminalUI.h"
#include <climits>
#include <vector>
#include <cstring>
#include <iostream>
#include <sstream>
#include <string>

#include "ElectionFileReader.h"
terminalUI::terminalUI() { displayResults(); };

std::vector<std::string> terminalUI::getFileName() const {
  std::vector<std::string> allFiles;
  std::string pathName;
  bool corPath = false;
  bool userDoneInputting = false;
  while (userDoneInputting == false) {
    std::cout << "Enter the ABSOLUTE file path of ballot CSV you would like to process: ";
    std::cin >> pathName;
    std::cout << "Ballot CSV entered is: " << pathName << "\n";
    std::ifstream file(pathName);  // file that is being read from

    if (pathName.substr(pathName.size() - 4) != ".csv") {
      std::cout << "**NEED TO ENTER VALID CSV**: \n";
      continue;
    } else if (!file.is_open()) {
      std::cerr << "**FAILED TO OPEN FILE**: " << pathName << std::endl;
      continue;
    } else {
      // checking if already in vector
      bool pathExists = false;
      for (const std::string& existingPath : allFiles) {
          if (existingPath == pathName) {
              pathExists = true;
              break;
          }
      }
      if(pathExists == true){
        std::cout << "ENTERED FILE ALREADY EXISTS, ENTER A DIFFERENT FILE\n";
        continue;
      }
      else{
        allFiles.push_back(pathName);
      }
      std::string userMultipleChoice;
      std::cout << "Do you want to enter another file? (y/n): ";
      std::cin >> userMultipleChoice;

      if(userMultipleChoice == "Y" || userMultipleChoice == "y"){
        userDoneInputting = false;
      }
      else{
        userDoneInputting = true;
      }

    }
  }
  return allFiles;
}

void terminalUI::displayResults() const {
  getFileName();
  // ElectionFileReader* efr = new ElectionFileReader();
  // efr->readFile(getFileName());
  // efr->getWinners();
  // std::cout << "\n"
  //           << "The winners of the election are: \n";
  // std::vector<Candidate*> winners = efr->getWinners();
  // for (Candidate* c : winners) {
  //   std::cout << c->getName() << std::endl;
  // }

  // bool corInput = false;
  // std::string chooseOpt;

  // while (corInput == false) {
  //   std::cout << "Would you like to display the audit file results? (y/n): ";
  //   std::cin >> chooseOpt;
  //   std::cout << "Option chosen: " << chooseOpt << "\n";

  //   if (chooseOpt == "n") {
  //     corInput = true;
  //   } else if (chooseOpt == "y") {
  //     std::cout << "\n" << efr->getAuditFileFromElection() << "\n";
  //     std::string auditFullFilePath = efr->getSourceFileFromElection().substr(0, efr->getSourceFileFromElection().length() - 4);
  //     auditFullFilePath.append("results.csv");
  //     std::cout << "Results written to: " << auditFullFilePath<< "\n";
  //     corInput = true;
  //   } else {
  //     std::cout << "**NEED TO CHOOSE y or n **: \n";
  //   }
  // }
  // free(efr);
}
