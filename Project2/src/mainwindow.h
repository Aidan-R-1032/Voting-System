/**
@brief File Name: mainwindow.h
Description: Header file for Qt GUI for Voting System that allows user to enter ballot file, calculate results and display theme
Author: Elvedin Handzic
*/

#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include "iUserInterface.h"
QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

/**
*@brief Main Window for Qt GUI for Voting System that allows user to enter ballot file, calculate results and display them. 
*/
class MainWindow : public QMainWindow, public iUserInterface {
  Q_OBJECT

 public:
   /**
   * @brief QT window constructor
   */
  MainWindow(QWidget *parent = nullptr);
  ~MainWindow();

  /**
   * @brief Retrieves the file path of csv
   * @return A string with filepath
   */
  std::vector<std::string> getFileName() const override;

  /**
   * @brief Displays the results on the QT window.
   */
  void displayResults() const override;
 private slots:
   /**
   * @brief Exits QT window
   */
  void on_ExitButton_clicked();
   /**
   * @brief opens linux file explorer to find ballot csv file and allows multiple files to be chosen
   */
  void on_SelectButton_clicked();
   /**
   * @brief runs and processes election file results
   */
  void on_RunElectionButton_clicked();

 private:
  Ui::MainWindow *ui;
  QVector<QString> fileNames;
};
#endif  // MAINWINDOW_H
