#include "Gui.h"

#include <QApplication>
#include <ctime>
#include <iostream>
#include <sstream>
#include <string>

#include "mainwindow.h"

Gui::Gui(QApplication &a, MainWindow &w) {
  // starting out qt window
  w.show();
  a.exec(); 
};

std::string Gui::getFileName() const { return "test"; }

void Gui::displayResults() const{}
