#include <iostream>
#include <sstream>
#include <string>

#include "CPL.h"
#include "Candidate.h"
#include "ElectionFileReader.h"
#include "OPL.h"
#include "terminalUI.h"
terminalUI::terminalUI(){
  displayResults();
};

std::string terminalUI::getFileName() {
  return "/home/handz020/school/repo-Team17/Project1/testing/CPL.csv";
}

void terminalUI::displayResults() {
  ElectionFileReader* efr = new ElectionFileReader();
  efr->readFile("/home/handz020/school/repo-Team17/Project1/testing/CPL.csv");
  efr->getWinners();

  // Use pointer syntax to access members of Candidate objects.
  // for (Candidate* c : winners) {
  //   std::cout << c->getName() << std::endl;
  // }
}
