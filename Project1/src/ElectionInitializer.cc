/**
File Name: ElectionInitializer.cc
Description: Kicks off the election process and opens UI based on user preferance
Author: Elvedin Handzic
*/

#include "ElectionInitializer.h"

#include <QApplication>

#include "iUserInterface.h"
#include "iostream"
#include "mainwindow.h"
#include "terminalUI.h"

ElectionInitializer::ElectionInitializer(std::string electionProcessStartDate,
                                         int uiType) {
  std::cout << "Election now processing on date: " << electionProcessStartDate
            << std::endl;
  this->electionProcessStartDate = electionProcessStartDate;
  this->uiType = uiType;
}

void ElectionInitializer::openUI() {
  terminalUI terminalObj; // creating terminalUI object

}

void ElectionInitializer::openUI(QApplication& a) {
  // opening QT window
  MainWindow* w = new MainWindow();
  w->show();
  a.exec();
}