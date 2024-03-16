#include "CPL.h"

//Algorithm 3 --> calculate the winners (CPL::calculateWinners)

std::vector<Candidate> CPL::calculateWinners() {
  std::vector<Candidate> winners;
  std::vector<std::pair<std::string, int >> remainders;
  int remainingSeats = getNumSeats();
  int divider = numBallots / getNumSeats();

  for (Party& p : parties) {
    p.setSeats(p.getVotes() / divider);
    remainingSeats -= p.getVotes() / divider;
    remainders.push_back(std::make_pair(p.getPartyKey(), p.getVotes() % divider));
  }

  //Did not create a function for sorting the vector in desending order! Someone make this one please !


  while (remainingSeats > 0) {
    Party& largestP = parties[0];
    largestP.setSeats(largestP.getSeats() + 1);
    remainingSeats--;
  }


  //For Party& p : Parties --> Did not finish implementation --> Check Aidan's PsuedoCode! Please make this one! 
}