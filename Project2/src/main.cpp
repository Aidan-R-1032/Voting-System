/**
File Name: main.cpp
Description: Main entry point for Voting System
Author: Elvedin Handzic
*/

#include <QApplication>
#include <chrono>
#include <ctime>
#include <iostream>
#include <sstream>

#include "ElectionInitializer.h"

int main(int argc, char* argv[]) {
  // Getting date, month and year when the program is ran to be used for record keeping
  std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
  std::time_t tt = std::chrono::system_clock::to_time_t(now);
  std::tm local_tm = *localtime(&tt);
  std::stringstream string_time;
  string_time << local_tm.tm_mon + 1 << "-" << local_tm.tm_mday << "-"
              << local_tm.tm_year + 1900;
  std::cout << "Election voting system run on: " << string_time.str() << '\n';
  int userOpt;
  // getting UI choice input from user
  std::cout << "Enter 1 to get UI or Enter 2 for terminal: " << '\n';
  std::cout << "NOTE: IF SSH YOU NEED TO USE OPTION 2 OR ENABLE X11 FORWARDING"
            << '\n';
  std::cin >> userOpt;
  if (userOpt == 1) {
    ElectionInitializer uiStart(string_time.str(), 1);
    // Needed for qt
    QApplication a(argc, argv);
    // opening UI
    uiStart.openUI(a);
  } else if (userOpt == 2) {
    ElectionInitializer uiStart(string_time.str(), 2);

    // opening terminal
    uiStart.openUI();

  } else {
    std::cout << "NEED TO INPUT 1 or 2" << userOpt << '\n';
  }
}
