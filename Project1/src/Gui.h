#ifndef GUI_H_
#define GUI_H_
#include <QApplication>
#include <iostream>
#include <string>
#include "iUserInterface.h"

#include "mainwindow.h"

/**
 * @class Gui
 * @brief This class represents the class that starts and works with QT window
 */
class Gui : iUserInterface{
 public:
  /**
   * @brief Constructor for a Gui object.
   */
  Gui(QApplication &a, MainWindow &w);

  /**
   * @brief Retrieves the file path of csv
   * @return A string with filepath
   */
  std::string getFileName() const override;

  /**
   * @brief Displays the results on the Gui.
   */
  void displayResults() const override;
};

#endif  // GUI_H_
