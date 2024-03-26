#ifndef TUI_H_
#define TUI_H_
#include <iostream>
#include <string>

/**
 * @class terminalUI
 * @brief This class represents the class that starts and works with QT window
 */
class terminalUI {
 public:
  /**
   * @brief Constructor for a Gui object.
   */
  terminalUI();

  /**
   * @brief Retrieves the file path of csv
   * @return A string with filepath
   */
  std::string getFileName();

  /**
   * @brief Displays the results on the terminalUI.
   */
  void displayResults();
};

#endif  // TUI_H_
