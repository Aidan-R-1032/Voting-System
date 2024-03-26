#include <iostream>
#include <sstream>
#include <string>
#include <cstring>
#include "CPL.h"
#include "Candidate.h"
#include "ElectionFileReader.h"
#include "OPL.h"
#include "terminalUI.h"
terminalUI::terminalUI(){
  displayResults();
};

std::string terminalUI::getFileName() {
  std::string pathName;
  bool corPath = false;
  while (corPath == false){
    std::cout << "Enter file path of ballot CSV you would like to process: ";
    std::cin >> pathName;
    std::cout << "Ballot CSV entered is: " << pathName << "\n";
    std::ifstream file(pathName);  // file that is being read from
    if (pathName.substr(pathName.size() - 4) != ".csv"){
      std::cout << "**NEED TO ENTER VALID CSV**: \n";
    }
    else if (!file.is_open()) {
      std::cerr << "**FAILED TO OPEN FILE**: " << pathName << std::endl;
    }
    else{
      corPath = true;
    }
  }
  return pathName;
}

void terminalUI::displayResults() {
  ElectionFileReader* efr = new ElectionFileReader();
  efr->readFile(getFileName());
  efr->getWinners();
  std::cout << "\n" << "The winners of the election are: \n";
  std::vector<Candidate*> winners = efr->getWinners();
  for (Candidate* c : winners) {
    std::cout << c->getName() << std::endl;
  }

  std::cout << "\n" << "Here are the detailed results: \n";
  bool corInput = false;
  std::string chooseOpt;

  while (corInput == false){
    std::cout << "Would you like to display the audit file results? (y/n): ";
    std::cin >> chooseOpt;
    std::cout << "Option chosen: " << chooseOpt << "\n";

    if (chooseOpt == "n"){
      corInput = true;
    }
    else if (chooseOpt == "y"){
      std::cout << "\n" << efr->getAuditFileFromElection();
      corInput = true;
    }
    else{
      std::cout << "**NEED TO CHOOSE y or n **: \n";
    }
  }







}
