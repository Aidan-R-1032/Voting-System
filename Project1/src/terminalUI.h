#ifndef TUI_H_
#define TUI_H_
#include <iostream>
#include <string>

#include "iUserInterface.h"
/**
 * @class terminalUI
 * @brief This class represents the class that starts and works with QT window
 */
class terminalUI : iUserInterface {
 public:
  /**
   * @brief Constructor for a Gui object.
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
