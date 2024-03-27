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
   * @brief Retrieves the file path of csv
   * @return A string with filepath
   */
  std::string getFileName() const override;

  /**
   * @brief Displays the results on the terminalUI.
   */
  void displayResults() const override;
};

#endif  // TUI_H_
