/**
File Name: ElectionInitializer.h
Description: Kicks off the election process and opens UI based on user preferance
Author: Elvedin Handzic
*/

#ifndef ELECTIONINIT_H_
#define ELECTIONINIT_H_

#include <iostream>
#include <string>
#include <vector>

#include "iUserInterface.h"
#include "mainwindow.h"

/**
 * @class ElectionInitializer
 * @brief This class servers as the intitializer for the election process
 */
class ElectionInitializer {
 public:
  /**
   * @brief Constructor for a ElectionInitializer object
   * @param electionProcessStartDate date when the election process is kicked
   * off in format <Day-Month-Year>
   * @param uiType selection of type of UI to processes election data with
   * choice of terminalUI or GUI
   */
  ElectionInitializer(std::string electionProcessStartDate, int uiType);
  /**
   * @brief used to open the terminal UI
   */
  void openUI();
  /**
   * @brief Constructor for a ElectionInitializer object
   * @param a the instance of QApplication needed for QT window
   */
  void openUI(QApplication &a);

 private:
  std::string electionProcessStartDate;
  int uiType;
};

#endif  // ELECTIONINIT_H_
