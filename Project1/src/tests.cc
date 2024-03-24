#include "gtest/gtest.h"
#include "Candidate.h" 
#include "Party.h"
#include "OPL.h"
#include "CPL.h"
#include "ElectionFileReader.h"


#include <fstream>
#include <sstream>
#include "CPL.h"
#include "OPL.h"



TEST(CandidateTest, ConstructorAndGetters) {
  Candidate candidate("John Doe", "Party A", 1);
  EXPECT_EQ(candidate.getName(), "John Doe");
  EXPECT_EQ(candidate.getParty(), "Party A");
  EXPECT_EQ(candidate.getPartyRank(), 1);
}

TEST(CandidateTest, SetAndGetVotes) {
  Candidate candidate("Jane Doe", "Party B", 2);
  candidate.setVotes(100); 
  EXPECT_EQ(candidate.getVotes(), 100);
}

TEST(PartyTest, Constructor) {
    Party p("Party A");
    EXPECT_EQ(p.getName(), "Party A");
}

TEST(PartyTest, AddCandidate) {
    Party p("Party A");
    Candidate c("John Doe", "Party A", 1);
    p.addCandidate(c);
    EXPECT_EQ(p.getCandidates().size(), 1);
    EXPECT_EQ(p.getCandidates()[0].getName(), "John Doe");
}
TEST_F(ElectionDataTypeTest, GetSetNumSeats) {
  EXPECT_EQ(election.getNumSeats(), 0);
  election.setNumSeats(10);
  EXPECT_EQ(election.getNumSeats(), 10);
}

TEST_F(ElectionDataTypeTest, GetNumCandidatesReturnsCorrectValue) {
  EXPECT_EQ(election.getNumCandidates(), 0);
  election.addCandidate(Candidate("Aidan"));
  EXPECT_EQ(election.getNumCandidates(), 1);
  election.addCandidate(Candidate("Rodrigo"));
  EXPECT_EQ(election.getNumCandidates(), 2);
}

TEST_F(ElectionDataTypeTest, AddPartyDoesNotAddDuplicateParties) {
  EXPECT_EQ(election.getNumParties(), 1);
  election.addParty(Party("Party 1"));
  EXPECT_EQ(election.getNumParties(), 2);
  election.addParty(Party("Party 2"));
  election.addParty(Party("Party 2"));
  // Checking if the duplicate party is added or not. Unit Test
  EXPECT_EQ(election.getNumParties(), 3);
}

TEST_F(ElectionDataTypeTest, AddPartyDoesNotAddDuplicateParties) {
  EXPECT_EQ(election.getNumParties(), 1);
  election.addParty(Party("Party 1"));
  EXPECT_EQ(election.getNumParties(), 2);
  // Creating or adding another same party should not increase the count.
  election.addParty(Party("Party 1"));
  EXPECT_EQ(election.getNumParties(), 2);
}

TEST_F(ElectionDataTypeTest, AddCandidateAddsCandidateToParty) {
  election.addParty(Party("Party 1"));
  election.addParty(Party("Party 2"));
  election.addCandidate(Candidate("Aidan"));
  election.addCandidate(Candidate("Rodrigo"));

  //Check if candidates are added to the right party. 

  EXPECT_EQ(election.getNumCandidates(), 2);
  EXPECT_EQ(election.getNumParties(), 3);
  EXPECT_EQ(election.parties[0].getNumCandidates(), 1); 
  // Party 1 is at Index 1 assumption. .
  EXPECT_EQ(election.parties[1].getNumCandidates(), 1);
  // Party 2 is at Indext 2 assumption..
}





int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}