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
TEST(CandidateTest, ConstructorAndGetters) {
  Candidate candidate("John Doe", "Party A", 1);
    EXPECT_EQ(p.getCandidates().size(), 1);
    EXPECT_EQ(p.getCandidates()[0].getName(), "John Doe");
}
TEST(PartyTest, VoteAndSeatManagement) {
    Party party("Test Party");
    party.setVotes(150);
    EXPECT_EQ(party.getVotes(), 150);

    party.setSeats(3);
    EXPECT_EQ(party.getSeats(), 3);
}

TEST(PartyTest, SortCandidatesByRank) {
    Party party("Sorting Party");
    Candidate c1("Candidate 1", "Sorting Party", 2);
    Candidate c2("Candidate 2", "Sorting Party", 1);
    party.addCandidate(c1);
    party.addCandidate(c2);
    party.sortCandidatesByRank();

    std::vector<Candidate> sortedCandidates = party.getCandidates();
    EXPECT_EQ(sortedCandidates[0].getName(), "Candidate 2");
    EXPECT_EQ(sortedCandidates[1].getName(), "Candidate 1");
}

TEST(OPLTest, CalculateWinners) {
    OPL opl; 
    ElectionFileReader reader;
    reader.readFile("../testing/OPL.csv");    
    std::vector<Candidate> winners = opl.calculateWinners();
    EXPECT_EQ(winners.size(), 2); 
    EXPECT_EQ(winners[0].getName(), "Expected Winner 1");
}

TEST(OPLTest, SortCandidatesByVotes) {
    OPL opl; 
    Party party("Sorting Party");
    Candidate c1("Candidate 1", "Sorting Party", 2);
    c1.setVotes(100);
    Candidate c2("Candidate 2", "Sorting Party", 1);
    c2.setVotes(500);
    party.addCandidate(c1);
    party.addCandidate(c2);
    std::vector<Candidate> candidates = party.getCandidates();
    opl.sortCandidatesByVotes(candidates);
    ASSERT_TRUE(candidates[0].getVotes() >= candidates[1].getVotes());
}

TEST(CPLTest, CalculateWinners) {
    CPL cpl; 
    ElectionFileReader reader;
    reader.readFile("../testing/CPL.csv");
    std::vector<Candidate> winners = cpl.calculateWinners();
    EXPECT_EQ(winners.size(), 1); 
    EXPECT_EQ(winners[0].getName(), "Sasha");
}

TEST(CPLTest, AllocatePartySeats) {
    CPL cpl;
    ElectionFileReader reader;
    reader.readFile("../testing/CPL.csv");
    cpl.allocatePartySeats();
    Party testParty = cpl.getParties()[0];
    EXPECT_EQ(testParty.getSeats(), 1);
}

TEST(ElectionFileReaderTest, ReadAndProcessCPLFile) {
    ElectionFileReader reader;
    reader.readFile("../testing/CPL.csv");
    std::vector<Candidate> winners = reader.getWinners("../testing/CPL.csv");
    EXPECT_EQ(winners.size(), 1);
    EXPECT_EQ(winners[0].getName(), "Sasha");
}

TEST(ElectionFileReaderTest, ReadAndProcessOPLFile) {
    ElectionFileReader reader;
    reader.readFile("../testing/OPL.csv");
    std::vector<Candidate> winners = reader.getWinners("../testing/OPL.csv");
    EXPECT_EQ(winners.size(), 2);
    EXPECT_EQ(winners[0].getName(), "Pike");
}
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