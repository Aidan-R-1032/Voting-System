/**
File Name: mainwindow.cpp
Description: Qt GUI for Voting System that allows user to enter ballot file, calculate results and display them
Author: Elvedin Handzic
*/

#include "mainwindow.h"
#include <QListWidget>
#include <QApplication>
#include <QDesktopServices>
#include <QDir>
#include <QFileDialog>
#include <QFileInfo>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QTextCodec>
#include <QTextStream>
#include <sstream>
#include <QVector>


#include "ElectionFileReader.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);
  ui->plainTextEdit->setReadOnly(true);
}
MainWindow::~MainWindow() { delete ui; }


// Quiting application if clicking exit button on QT window
void MainWindow::on_ExitButton_clicked() { QCoreApplication::quit(); }

// Opens linux file explorer to find ballot file and assigns value to field
void MainWindow::on_SelectButton_clicked() {
   QStringList fileNames = QFileDialog::getOpenFileNames(this, tr("Open CSV"), "/home",
                                                          tr("CSV files (*.csv)"));

    ui->listWidget->clear();  
    for (const QString& file : fileNames) {
        
        ui->listWidget->addItem(file);
    }
}

// processes data from selected ballot file
void MainWindow::on_RunElectionButton_clicked() {
  // START ELECTION
  if (ui->listWidget->count() == 0) {
    QMessageBox::warning(
        this, tr("FILE SELECTION ERROR"),
        tr("NEED TO SELECT CSV FIRST BY CLICKING SELECT BUTTON"));

  } else {
    displayResults();
  }
}

// Cant implenent in UI, keep on default
std::vector<std::string> MainWindow::getFileName() const {   
  std::vector<std::string> allFiles;
return allFiles; 
}


// runs election data from ballot and displays data to QT window
void MainWindow::displayResults() const {
  ElectionFileReader* efr = new ElectionFileReader();
  std::vector<std::string> fileList;
  for(int i = 0; i < ui->listWidget->count(); ++i)
{
    QString str = ui->listWidget->item(i)->text();
    fileList.push_back(str.toStdString());
}

  efr->readFiles(fileList);
    std::stringstream
        winnerString;  // winnerString - winnerString to return data

    winnerString << "\n"
                 << "The winners of the election are: \n";
    std::vector<Candidate*> winners = efr->getWinners();
    for (Candidate* c : winners) {
      winnerString << c->getName() << "\n";
    }
    QString qAuditFile = QString::fromStdString(
        winnerString.str() + "\n\n" + efr->getAuditFileFromElection());
    ui->plainTextEdit->setPlainText(qAuditFile);
    std::string auditFullFilePath = "Results: " + efr->getSourceFileFromElection().substr(0, efr->getSourceFileFromElection().length() - 4);
    auditFullFilePath.append("results.csv");
    QString qAuditFilePath = QString::fromStdString(auditFullFilePath);
    ui->AuditFilePath->setText(qAuditFilePath);
    delete(efr);
    }
