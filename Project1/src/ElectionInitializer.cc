#include "ElectionInitializer.h"
#include <QApplication>
#include "mainwindow.h"
#include "iostream"
#include "terminalUI.h"
#include "iUserInterface.h"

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