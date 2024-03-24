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

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}