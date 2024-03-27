#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "iUserInterface.h"
QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow, public iUserInterface
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

  /**
   * @brief Retrieves the file path of csv
   * @return A string with filepath
   */
  std::string getFileName() const override;

  /**
   * @brief Displays the results on the Gui.
   */
  void displayResults() const override;
private slots:
    void on_ExitButton_clicked();

    void on_SelectButton_clicked();

    void on_RunElectionButton_clicked();

private:
    Ui::MainWindow *ui;
    QString fileName;
};
#endif // MAINWINDOW_H
