#ifndef PARTY_H_
#define PARTY_H_

#include "Candidate.h" 
#include <iostream>
#include <string>
#include <vector>

/**
 * @class Party
 * @brief represents an party in a politcal system that can participate in an election.
 * @return Each function has their own respective returns but the class itself does not return anything.
 * @throws ExceptionType | There are no ExceptionType when an exception is thrown.
 */
class Party {
 public:
  /**
   * @brief Constructor for a party object
   * @param name the name of the party
   * @return No return as this is the class Party. 
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   */
  Party(std::string name) {
    this->name = name;
    static int currentKey = 0;
    key = currentKey;
    currentKey++;
  }
  /**
  * @brief Gets the name of the party
  * @param String name
  * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
  * @return returns the name of the party.
  */
  std::string getName() { return name; }
  /**
   * @brief gets the candidates who are members of this party
   * @param no parameters need as this is a get Function.
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @return std::string<Candidate> that represents a list of the candidates
   */
  std::vector<Candidate*> getCandidates() { return this->candidates; }
  /**
   * @brief adds a candidate to the party
   * @param No parameters need as this is a get Function.
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @return Returns the candidate that is being pointed at.
   */
  void addCandidate(Candidate* c) { candidates.push_back(c); }
  /**
   * @brief gets the number of votes this party has received
   * @param Specific Candidate "c".
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @return the number of votes this party has received
   */
  int getVotes() { return votes; }
  /**
   * @brief alters the number of votes that this party has received
   * @param v the new number of votes
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @return returns the number of votes.
   */
  void setVotes(int v) { votes = v; }
  /**
   * @brief gets the number of seats that the party has won
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @param the number of v is equal to the amount of votes that are to be set.
   * @return no Return | Void Function
   */
  int getSeats() { return seats; }
  /**
   * @brief alters the number of seats that the party has won
   * @param s the new number of seats
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @return Returns the number of seats. 
   */
  void setSeats(int s) { seats = s; }
    /**
   * @brief sorts the candidates by their party rank
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   */
  void sortCandidatesByRank() {}
  /**
   * @brief gets the party key
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @return Returns the party key. 
   */
  int getPartyKey() { return key; }
  /**
   * @brief gets the first seat allocation
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @return Returns the first seat allocation 
   */
  int getFirstAlloc() { return firstAlloc; }
  /**
   * @brief gets the second seat allocation
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @return Returns the second seat allocation 
   */
  int getSecondAlloc() { return secondAlloc; }
  /**
   * @brief gets the remainder for seat allocation
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @return Returns the remainder for seat allocatoin
   */
  int getRemainder() { return remainder; }
  /**
   * @brief sets the first seat allocation
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @param f the first seat allocation 
   */
  void setFirstAlloc(int f) { firstAlloc = f; }
  /**
   * @brief sets the second seat allocation
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @param s the second seat allocation 
   */
  void setSecondAlloc(int s) { secondAlloc = s; }
  /**
   * @brief sets the remainder for seat allocation
   * @throws ExceptionType | There are no ExceptionType when an exception is thrown. 
   * @param r the remainder 
   */
  void setRemainder(int r) { remainder = r; }



 private:
  std::string name;
  std::vector<Candidate*> candidates;
  int votes = 0;
  int seats = 0;
  int key;
  int firstAlloc = 0;
  int secondAlloc = 0;
  int remainder = 0;
};

#endif  // PARTY_H_
