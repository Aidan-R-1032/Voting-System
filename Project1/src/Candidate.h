/**
File Name: Candidate.cc
Description: Header file responsible for candidate to represent the candidates as objects 
Author: Aidan Ruiz
*/


#ifndef CANDIDATE_H_
#define CANDIDATE_H_

#include <iostream>
#include <string>
#include <vector>

/**
 * @class Candidate
 * @brief represents a candidate in a election who may or may not belong to a
 * party.
 * @return There is no return value for this class except the functions below
 * that may have a return value.
 * @throws ExceptionType | There are no ExceptionType when an exception is
 * thrown.
 */
class Candidate {
 public:
  /**
   * @brief Constructor for a party object
   * @param name the name of the candidate
   * @param party the party that the candidate is a member of
   * @param ranking the candidates rank within their party
   * @return No Return value for this | Default Constructor.
   * @throws ExceptionType | There are no ExceptionType when an exception is
   * thrown.
   */
  Candidate(std::string name, std::string party, int ranking);

  /**
   * @brief gets the name of the candidate
   * @param no parameters
   * @return string representing the name of the candidate
   * @throws ExceptionType | There are no ExceptionType when an exception is
   * thrown.
   */
  std::string getName();
  /**
   * @brief gets the associated party of the candidate
   * @param no parameters
   * @throws ExceptionType | There are no ExceptionType when an exception is
   * thrown.
   * @return string representing the party name
   */
  std::string getParty();
  /**
   * @brief gets the candidates party rank
   * @return the party rank of the candidate
   * @param no paramters needed.
   * @throws ExceptionType | There are no ExceptionType when an exception is
   * thrown.
   */
  int getPartyRank();
  /**
   * @brief gets the number of votes the candidate has received
   * @return the number of votes the candidate has received
   * @param no parameters
   * @throws ExceptionType | There are no ExceptionType when an exception is
   * thrown.
   */
  int getVotes();
  /**
   * @brief alters the number of votes the candidate has received
   * @param v the number to set the vote tally to
   * @return returns the votes | Void function
   * @throws ExceptionType | There are no ExceptionType when an exception is
   * thrown.
   */
  void setVotes(int v);

  /**
   * @brief sets coin toss result
   * @param result results number
   */
  void setCoinTossResult(int result);
  /**
   * @brief sets coin toss result
   * @return returns cointoss result
   */
  int getCoinTossResult();

 private:
  std::string name;
  std::string party;
  int ranking;
  int votes = 0;
  int coinTossResult;
};

#endif  // CANDIDATE_H_
