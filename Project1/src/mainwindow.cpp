#include "mainwindow.h"
#include "ui_mainwindow.h"


#include <QApplication>
#include <QDir>
#include <QFileInfo>
#include <QMessageBox>
#include <QPushButton>
#include <QRegularExpression>
#include <QTextStream>
#include <QTextCodec>
#include <QDesktopServices>
#include <QFileDialog>




MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
}
MainWindow::~MainWindow()
{
    delete ui;
}


void MainWindow::on_ExitButton_clicked()
{
    QCoreApplication::quit();
}


void MainWindow::on_SelectButton_clicked()
{
    fileName = QFileDialog::getOpenFileName(this,tr("Open CSV"), "/home", tr("CSV files (*.csv)"));

    ui->FilePathDisplay->setText(fileName);
}


void MainWindow::on_RunElectionButton_clicked()
{
    // START ELECTION
    if(fileName.isEmpty()){
        QMessageBox::warning(this, tr("FILE SELECTION ERROR"),tr("NEED TO SELECT CSV FIRST BY CLICKING SELECT BUTTON"));

    }
    else{
        //RUN
    }
}

