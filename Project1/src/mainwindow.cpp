#include "mainwindow.h"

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

#include "ElectionFileReader.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
  ui->setupUi(this);
  ui->plainTextEdit->setReadOnly(true);
}
MainWindow::~MainWindow() { delete ui; }

void MainWindow::on_ExitButton_clicked() { QCoreApplication::quit(); }

void MainWindow::on_SelectButton_clicked() {
  fileName = QFileDialog::getOpenFileName(this, tr("Open CSV"), "/home",
                                          tr("CSV files (*.csv)"));

  ui->FilePathDisplay->setText(fileName);
}

void MainWindow::on_RunElectionButton_clicked() {
  // START ELECTION
  if (fileName.isEmpty()) {
    QMessageBox::warning(
        this, tr("FILE SELECTION ERROR"),
        tr("NEED TO SELECT CSV FIRST BY CLICKING SELECT BUTTON"));

  } else {
    ElectionFileReader* efr = new ElectionFileReader();
    efr->readFile(ui->FilePathDisplay->text().toStdString());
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
  }
}

std::string MainWindow::getFileName() const { return "test"; }

void MainWindow::displayResults() const {}
