#include "gtest/gtest.h"
#include "OPL.h"



#include <fstream>
#include <sstream>

TEST(ElectionDataTypeTest, GetSetNumSeats) {
  OPL* election = new OPL();
  EXPECT_EQ(election->getNumSeats(), 0);
  election->setNumSeats(10);
  EXPECT_EQ(election->getNumSeats(), 10);
}

TEST(ElectionDataTypeTest, GetNumCandidatesReturnValue) {
  OPL* election = new OPL();
  EXPECT_EQ(election->getNumCandidates(), 0) << "This isn't 0.";
  Candidate* Aidan = new Candidate("Aidan", "Democrat", 1);
  election->addCandidate(Aidan);
  EXPECT_EQ(election->getNumCandidates(), 1);
  Candidate* Rodrigo = new Candidate("Rodrigo", "Green Party", 5);
  election->addCandidate(Rodrigo);
  EXPECT_EQ(election->getNumCandidates(), 2);
  Candidate* Elvedin = new Candidate("Elvedin", "Republican", 7);
  election->addCandidate(Elvedin);
  EXPECT_EQ(election->getNumCandidates(), 3);
}

TEST(ElectionDataTypeTest, GetNumPartiesReturnValue) {
  OPL* election = new OPL();
  EXPECT_EQ(election->getNumParties(), 0);
  election->addParty(new Party("Party 1"));
  EXPECT_EQ(election->getNumParties(), 1);
  election->addParty(new Party("Party 2"));
  EXPECT_EQ(election->getNumParties(), 2);
}

int main(int argc, char **argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}
