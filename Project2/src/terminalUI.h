/**
File Name: terminalUI.h
Description: Header file for terminal UI for Voting System that allows user to enter ballot file, calculate results and display them
Author: Elvedin Handzic
*/

#ifndef TUI_H_
#define TUI_H_
#include <iostream>
#include <string>

#include "iUserInterface.h"
/**
 * @class terminalUI
 * @brief This class represents terminalUI that users can input into the software via the terminal
 */
class terminalUI : iUserInterface {
 public:
  /**
   * @brief Constructor for terminalUI
   */
  terminalUI();

  /**
   * @brief Retrieves the file path of a single CSVs or multiple CSVs
   * @return A vector with CSV filepaths
   */
  std::vector<std::string> getFileName() const override;

  /**
   * @brief Displays the results on the terminalUI.
   */
  void displayResults() const override;
};

#endif  // TUI_H_
