/**
File Name: IElectionDataType.h
Description: Interface that defines functionality for different election types
(OPL, CPL) Author: Aidan Ruiz
*/

#ifndef IELECTIONDATATYPE_H_
#define IELECTIONDATATYPE_H_

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

#include "Candidate.h"
#include "Party.h"

/**
 * @class IElectionDataType
 * @brief represents an election in a politcal system
 */
class IElectionDataType {
 public:
  /**
   * @brief Determines the winners of an election
   * @return vector containing Candidate objects that represent winners
   */
  virtual std::vector<Candidate*> calculateWinners() = 0;
  /**
   * @brief Writes the audit file containing for this election
   */
  void generateAuditFile(std::vector<Candidate*> winners) {
    if (winners.size() == 0) {
      std::cout << "impossible to write audit file with no winners"
                << std::endl;
      return;
    }
    std::stringstream aS;  // as - auditString to return data

    if (electionType != "CPL") {
      allocatePartySeats();
    }
    std::ofstream fout;
    std::string outputFile = sourceFile.substr(0, sourceFile.length() - 4);
    outputFile.append("results");
    outputFile.append(electionType);
    std::chrono::system_clock::time_point now = std::chrono::system_clock::now();
    std::time_t tt = std::chrono::system_clock::to_time_t(now);
    std::tm local_tm = *localtime(&tt);
    std::stringstream string_time;
    string_time << local_tm.tm_mon + 1  << local_tm.tm_mday << local_tm.tm_year + 1900 << local_tm.tm_hour << local_tm.tm_min << local_tm.tm_sec;
    outputFile.append(string_time.str());
    outputFile.append(".csv");    fout.open(outputFile);

    fout << "Election Type: " << electionType << "\n";
    aS << "Election Type: " << electionType << "\n";
    fout << "Number of Parties: " << numParties << "\n";
    aS << "Number of Parties: " << numParties << "\n";
    fout << "Number of Ballots: " << numBallots << "\n";
    aS << "Number of Ballots: " << numBallots << "\n";
    fout << "Number of Seats: " << numSeats << "\n";
    aS << "Number of Seats: " << numSeats << "\n";

    for (Party* p : parties) {  // organizes candidates by party
      fout << p->getName() << " Party\n";
      aS << p->getName() << " Party\n";
      std::vector<Candidate*> partyCandidates = p->getCandidates();
      for (Candidate* c : partyCandidates) {
        fout << c->getName() << "\n";
        aS << c->getName() << "\n";
      }
      fout << "\n";
      aS << "\n";
    }
    fout << "Largest Remainder Approach Calculation: ";
    aS << "Largest Remainder Approach Calculation: ";
    fout << numBallots << "/" << numSeats << "=" << numBallots / numSeats
         << "\n";
    aS << numBallots << "/" << numSeats << "=" << numBallots / numSeats << "\n";

    fout << "Parties, Votes, FirstAllocation Of Seats, Remaining Votes, Second "
            "Allocation of Seats, Final Seat Total, % of Vote to % of Seats\n";
    aS << "Parties, Votes, FirstAllocation Of Seats, Remaining Votes, Second "
          "Allocation of Seats, Final Seat Total, % of Vote to % of Seats\n";
    for (Party* p : parties) {
      fout << p->getName() << ",";
      aS << p->getName() << ",";
      fout << p->getVotes() << ",";
      aS << p->getVotes() << ",";
      fout << p->getFirstAlloc() << ",";
      aS << p->getFirstAlloc() << ",";
      fout << p->getRemainder() << ",";
      aS << p->getRemainder() << ",";
      fout << p->getSecondAlloc() << ",";
      aS << p->getSecondAlloc() << ",";
      fout << p->getSeats() << ",";
      aS << p->getSeats() << ",";
      int percentOfVote = int((static_cast<double>(p->getVotes()) /
                               static_cast<double>(numBallots)) *
                              100.0);
      int percentOfSeats = int(
          (static_cast<double>(p->getSeats()) / static_cast<double>(numSeats)) *
          100.0);
      fout << percentOfVote << "% / " << percentOfSeats << "%\n";
      aS << percentOfVote << "% / " << percentOfSeats << "%\n";
    }
    fout << "\nWinners:\n";
    aS << "\nWinners:\n";
    for (Candidate* c : winners) {
      fout << c->getName() << "," << c->getParty() << "\n";
      aS << c->getName() << "," << c->getParty() << "\n";
    }
    fout.close();
    auditString = aS.str();
  }
  /**
   * @brief Allocates seats to parties based on the largest remainder method
   * @param no parameters needed.
   * @return None because it is a void function.
   * @throws ExceptionType | There are no ExceptionType when an exception is
   * thrown.
   */
  void allocatePartySeats() {
    int remainingSeats = numSeats;        // number of seats to be distributed
    int divider = numBallots / numSeats;  // used for first allocation of seats

    for (Party* p : parties) {
      int seats = p->getVotes() / divider;
      int remainder = p->getVotes() % divider;
      p->setSeats(seats);  // first allocation of seats
      p->setFirstAlloc(seats);
      p->setRemainder(remainder);
      remainingSeats -= seats;
    }
    std::sort(parties.begin(), parties.end(), [](Party* a, Party* b) {
      return a->getRemainder() < b->getRemainder();
    });
    int index = 1;
    while (remainingSeats > 0) {  // while seats remain
      Party* largestRemainParty = parties[parties.size() - index];
      largestRemainParty->setSecondAlloc(1);
      largestRemainParty->setSeats(largestRemainParty->getSeats() + 1);
      index++;
      remainingSeats -= 1;
    }
  }

  void preAssignCoinTossResults() {
    srand(static_cast<unsigned int>(time(nullptr)));
    for (Candidate* candidate : candidates) {
      candidate->setCoinTossResult(rand() % 2);
    }
  }
  /**
   * @brief determines which of two candidates wins in the event of a tie
   * @param candidate1 the first candidate participating
   * @param candidate2 the second candidate participating
   * @return 1 if candidate1 wins, 0 if candidate2 wins
   */
  int tieBreaker(Candidate* candidate1, Candidate* candidate2) {
    if (candidate1->getCoinTossResult() == candidate2->getCoinTossResult()) {
      return candidate1->getName() < candidate2->getName() ? 1 : 0;
    }
    return candidate1->getCoinTossResult() > candidate2->getCoinTossResult()
               ? 1
               : 0;
  }
  // int tieBreaker(Candidate* candidate1, Candidate* candidate2) {

  //   srand(time(0));
  //   int randomNum = rand();
  //   return randomNum % 2;
  // }
  /**
   * @brief returns the number of seats up for election
   * @return the number of seats up for election
   */
  int getNumSeats() { return numSeats; }
  /**
   * @brief alters the number of seats up for election
   * @param s the new number of seats up for electoin
   */
  void setNumSeats(int s) { numSeats = s; }
  /**
   * @brief returns the number of ballots up for election
   * @return the number of ballots up for election
   */
  int getNumBallots() { return numBallots; }
  /**
   * @brief alters the number of ballots
   * @param b the new number of ballots
   */
  void setNumBallots(int b) { numBallots = b; }
  /**
   * @brief gets the number of candidates participating in this election
   * @return the number of candidates participating in the election
   */
  int getNumCandidates() { return candidates.size(); }
  /**
   * @brief gets the number of parties participating in this election
   * @return the number of parties participating in the election
   */
  int getNumParties() { return parties.size(); }
  /**
   * @brief adds a party to the election, no two parties can have the same name
   */
  void addParty(Party* p) {
    bool ok = true;
    for (Party* party : parties) {
      if (party->getName().compare(p->getName()) == 0) {
        ok = false;
      }
    }
    if (ok) {
      parties.push_back(p);
      numParties += 1;
    }
  }
  /**
   * @brief adds a candidate to the election
   */
  void addCandidate(Candidate* c) {
    for (Party* party : parties) {
      if (party->getName().compare(c->getParty()) == 0) {
        party->addCandidate(c);
        numCandidates++;
        break;
      }
    }
    candidates.push_back(c);
  }
  /**
   * @brief sets the name of the source file
   * @param sf the name of the source file
   */
  void setSourceFile(std::string sf) { sourceFile = sf; }
  /**
   * @brief gets the name of the file where the data originated
   */
  std::string getSourceFile() { return sourceFile; }
  /**
   * @brief adds a vote to the candidate in the vector at a specified index
   * @param index the index of the candidate in the candidates vector
   */
  void addCandidateVote(int index) {
    Candidate* c = candidates[index];
    c->setVotes(c->getVotes() + 1);
  }
  std::string getAuditFile() { return auditString; }
  /**
   * @brief adds a vote to the candidate in the vector at a specified index
   * @param index the index of the candidate in the candidates vector
   */
  void addPartyVote(int index) {
    Party* p = parties[index];
    p->setVotes(p->getVotes() + 1);
  }
  /**
   * @brief gets the candidate at a specific index
   * @param index the index of the candidate in the candidates vector
   */
  Candidate* candidateAt(int index) { return candidates[index]; }
  /**
   * @brief gets the party at a specific index
   * @param index the index of the party in the parties vector
   */
  Party* partyAt(int index) { return parties[index]; }

  std::vector<Party*> getParties() { return parties; }

  virtual void readMultipleFiles(std::vector<std::string> filenames) = 0;



 protected:
  int numSeats = 0;
  int numBallots = 0;
  int numCandidates = 0;
  int numParties = 0;
  std::vector<Party*> parties = {};
  std::vector<Candidate*> candidates = {};
  std::string sourceFile;
  std::string auditString;
  std::string electionType = "undefined";
};

#endif  // IELECTIONDATATYPE_H_
