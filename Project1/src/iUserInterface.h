/**
File Name: iUserInterface.h
Description: Interface that both UI types implement to read the file in and then calculate and display results
Author: Elvedin Handzic
*/

#ifndef IUSERINTERFACE_H_
#define IUSERINTERFACE_H_

#include <string>

/**
 * @class iUserInterface
 * @brief Interface used by the classes that implement input/output for the Voting System
 */
class iUserInterface {
 public:
  /**
   * @brief gets the file name path needed for running the election
   * @return returns full pathname of ballot file
   */
  virtual std::string getFileName() const = 0;
  /**
   * @brief displays the winners for the election and audit file results if user requests
   */
  virtual void displayResults() const = 0;
};

#endif  // IUSERINTERFACE_H_
