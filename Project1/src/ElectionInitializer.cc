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
  std::cout << "STARTING Using Terminal now " << std::endl;
  terminalUI terminalObj;
}

void ElectionInitializer::openUI(QApplication& a) {
  MainWindow* w = new MainWindow();
  w->show();
  a.exec();
}