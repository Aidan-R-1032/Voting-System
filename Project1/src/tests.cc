/**
File Name: Candidate.cc
Description: Google Unit Test
Author: Rodrigo Alanis
*/
#include "gtest/gtest.h"

#include <fstream>
#include <sstream>

#include "CPL.h"
#include "Candidate.h"
#include "ElectionFileReader.h"
#include "OPL.h"
#include "MPO.h"
#include "MV.h"
#include "Party.h"
#include "IElectionDataType.h"
#include "CPL.h"
#include "Candidate.h"
#include "ElectionFileReader.h"
#include "OPL.h"
#include "MPO.h"
#include "Party.h"
#include "IElectionDataType.h"

// TEST(CandidateTest, ConstructorAndGetters) {
//   Candidate* candidate = new Candidate("John Doe", "Party A", 1);
//   EXPECT_EQ(candidate->getName(), "John Doe");
//   EXPECT_EQ(candidate->getParty(), "Party A");
//   EXPECT_EQ(candidate->getPartyRank(), 1);
// }

// TEST(CandidateTest, SetAndGetVotes) {
//   Candidate* candidate = new Candidate("Jane Doe", "Party B", 2);
//   candidate->setVotes(100);
//   EXPECT_EQ(candidate->getVotes(), 100);
// }

// TEST(PartyTest, Constructor) {
//   Party p("Party A");
//   EXPECT_EQ(p.getName(), "Party A");
// }

// TEST(PartyTest, AddCandidate) {
//   Party p("Party A");
//   Candidate* c = new Candidate("John Doe", "Party A", 1);
//   p.addCandidate(c);
//   EXPECT_EQ(p.getCandidates().size(), 1);
//   EXPECT_EQ(p.getCandidates()[0]->getName(), "John Doe");
// }

// TEST(PartyTest, VoteAndSeatManagement) {
//   Party party("Test Party");
//   party.setVotes(150);
//   EXPECT_EQ(party.getVotes(), 150);

//   party.setSeats(3);
//   EXPECT_EQ(party.getSeats(), 3);
// }

// TEST(PartyTest, SortCandidatesByRank) {
//   Party party("Sorting Party");
//   Candidate* c1 = new Candidate("Candidate 1", "Sorting Party", 2);
//   Candidate* c2 = new Candidate("Candidate 2", "Sorting Party", 1);
//   party.addCandidate(c1);
//   party.addCandidate(c2);
//   party.sortCandidatesByRank();

//   std::vector<Candidate*> sortedCandidates = party.getCandidates();
//   EXPECT_EQ(sortedCandidates[0]->getName(), "Candidate 2");
//   EXPECT_EQ(sortedCandidates[1]->getName(), "Candidate 1");
// }

// TEST(OPLTest, CalculateWinners) {
//   OPL* opl = new OPL();
//   opl->setNumSeats(2);
//   opl->setNumBallots(9);
//   Candidate* c1 = new Candidate("Pike", "Democrat", 0);
//   Candidate* c2 = new Candidate("Lucy", "Democrat", 0);
//   Candidate* c3 = new Candidate("Beiye", "Democrat", 0);
//   Candidate* c4 = new Candidate("Etta", "Republican", 0);
//   Candidate* c5 = new Candidate("Alawa", "Republican", 0);
//   Candidate* c6 = new Candidate("Sasha", "Independent1", 0);
//   opl->addCandidate(c1);
//   opl->addCandidate(c2);
//   opl->addCandidate(c3);
//   opl->addCandidate(c4);
//   opl->addCandidate(c5);
//   opl->addCandidate(c6);

//   opl->addCandidateVote(0);
//   opl->addCandidateVote(0);
//   opl->addCandidateVote(1);
//   opl->addCandidateVote(4);
//   opl->addCandidateVote(5);
//   opl->addCandidateVote(3);
//   opl->addCandidateVote(3);
//   opl->addCandidateVote(4);
//   opl->addCandidateVote(5);
//   delete(c1);
//   delete(c2);
//   delete(c3);
//   delete(c4);
//   delete(c5);
//   delete(c6);
//   std::vector<Candidate*> winners = opl->calculateWinners();
//   EXPECT_EQ(winners.size(), 2);
//   EXPECT_EQ(winners[0]->getName(), "Alawa");
// }

// TEST(OPLTest, SortCandidatesByVotes) {
//   OPL opl;
//   Party party("Sorting Party");
//   Candidate* c1 = new Candidate("Candidate 1", "Sorting Party", 2);
//   c1->setVotes(100);
//   Candidate* c2 = new Candidate("Candidate 2", "Sorting Party", 1);
//   c2->setVotes(500);
//   opl.addParty(&party);
//   opl.addCandidate(c1);
//   opl.addCandidate(c2);
//   opl.sortCandidatesByVotes();
//   ASSERT_TRUE(opl.candidateAt(0)->getVotes() >= opl.candidateAt(1)->getVotes());
// }
// TEST(ElectionDataTypeTest, GetSetNumSeats) {
//   OPL* election = new OPL();
//   EXPECT_EQ(election->getNumSeats(), 0);
//   election->setNumSeats(10);
//   EXPECT_EQ(election->getNumSeats(), 10);
// }

// TEST(ElectionDataTypeTest, GetNumCandidatesReturnValue) {
//   OPL* election = new OPL();
//   EXPECT_EQ(election->getNumCandidates(), 0) << "This isn't 0.";
//   Candidate* Aidan = new Candidate("Aidan", "Democrat", 1);
//   election->addCandidate(Aidan);
//   EXPECT_EQ(election->getNumCandidates(), 1);
//   Candidate* Rodrigo = new Candidate("Rodrigo", "Green Party", 5);
//   election->addCandidate(Rodrigo);
//   EXPECT_EQ(election->getNumCandidates(), 2);
//   Candidate* Elvedin = new Candidate("Elvedin", "Republican", 7);
//   election->addCandidate(Elvedin);
//   EXPECT_EQ(election->getNumCandidates(), 3);
// }

// TEST(ElectionDataTypeTest, GetNumPartiesReturnValue) {
//   OPL* election = new OPL();
//   EXPECT_EQ(election->getNumParties(), 0);
//   election->addParty(new Party("Party 1"));
//   EXPECT_EQ(election->getNumParties(), 1);
//   election->addParty(new Party("Party 2"));
//   EXPECT_EQ(election->getNumParties(), 2);
// }

// TEST(CPLTest, CalculateWinners) {
//   CPL* cpl = new CPL();
//   cpl->setNumSeats(3);
//   cpl->setNumBallots(9);
//   Candidate* c1 = new Candidate("Joe", "Democrat", 1);
//   Candidate* c2 = new Candidate("Sally", "Democrat", 2);
//   Candidate* c3 = new Candidate("Ahmed", "Democrat", 3);
//   Candidate* c4 = new Candidate("Allen", "Republican", 1);
//   Candidate* c5 = new Candidate("Nikki", "Republican", 2);
//   Candidate* c6 = new Candidate("Taihui", "Republican", 3);
//   Candidate* c7 = new Candidate("Sarah", "New Wave", 1);
//   Candidate* c8 = new Candidate("Xinyue", "Reform", 1);
//   Candidate* c9 = new Candidate("Nikita", "Reform", 2);
//   Candidate* c10 = new Candidate("Bethany", "Green", 1);
//   Candidate* c11 = new Candidate("Mike", "Independent", 1);
//   Party* p1 = new Party("Democrat");
//   Party* p2 = new Party("Republican");
//   Party* p3 = new Party("New Wave");
//   Party* p4 = new Party("Reform");
//   Party* p5 = new Party("Green");
//   Party* p6 = new Party("Independent");

//   cpl->addParty(p1);
//   cpl->addParty(p2);
//   cpl->addParty(p3);
//   cpl->addParty(p4);
//   cpl->addParty(p5);
//   cpl->addParty(p6);

//   cpl->addCandidate(c1);
//   cpl->addCandidate(c2);
//   cpl->addCandidate(c3);
//   cpl->addCandidate(c4);
//   cpl->addCandidate(c5);
//   cpl->addCandidate(c6);
//   cpl->addCandidate(c7);
//   cpl->addCandidate(c8);
//   cpl->addCandidate(c9);
//   cpl->addCandidate(c10);
//   cpl->addCandidate(c11);

//   cpl->addPartyVote(0);
//   cpl->addPartyVote(0);
//   cpl->addPartyVote(1);
//   cpl->addPartyVote(4);
//   cpl->addPartyVote(5);
//   cpl->addPartyVote(3);
//   cpl->addPartyVote(3);
//   cpl->addPartyVote(0);
//   cpl->addPartyVote(1);
//   std::vector<Candidate*> winners = cpl->calculateWinners();
//   EXPECT_EQ(winners.size(), 3);
//   EXPECT_EQ(winners[0]->getName(), "Joe");
// }

// TEST(CPLTest, AllocatePartySeats) {
//   CPL* cpl = new CPL();
//   cpl->setNumSeats(3);
//   cpl->setNumBallots(9);
//   Candidate* c1 = new Candidate("Joe", "Democrat", 1);
//   Candidate* c2 = new Candidate("Sally", "Democrat", 2);
//   Candidate* c3 = new Candidate("Ahmed", "Democrat", 3);
//   Candidate* c4 = new Candidate("Allen", "Republican", 1);
//   Candidate* c5 = new Candidate("Nikki", "Republican", 2);
//   Candidate* c6 = new Candidate("Taihui", "Republican", 3);
//   Candidate* c7 = new Candidate("Sarah", "New Wave", 1);
//   Candidate* c8 = new Candidate("Xinyue", "Reform", 1);
//   Candidate* c9 = new Candidate("Nikita", "Reform", 2);
//   Candidate* c10 = new Candidate("Bethany", "Green", 1);
//   Candidate* c11 = new Candidate("Mike", "Independent", 1);
//   Party* p1 = new Party("Democrat");
//   Party* p2 = new Party("Republican");
//   Party* p3 = new Party("New Wave");
//   Party* p4 = new Party("Reform");
//   Party* p5 = new Party("Green");
//   Party* p6 = new Party("Independent");

//   cpl->addParty(p1);
//   cpl->addParty(p2);
//   cpl->addParty(p3);
//   cpl->addParty(p4);
//   cpl->addParty(p5);
//   cpl->addParty(p6);

//   cpl->addCandidate(c1);
//   cpl->addCandidate(c2);
//   cpl->addCandidate(c3);
//   cpl->addCandidate(c4);
//   cpl->addCandidate(c5);
//   cpl->addCandidate(c6);
//   cpl->addCandidate(c7);
//   cpl->addCandidate(c8);
//   cpl->addCandidate(c9);
//   cpl->addCandidate(c10);
//   cpl->addCandidate(c11);

//   cpl->addPartyVote(0);
//   cpl->addPartyVote(0);
//   cpl->addPartyVote(1);
//   cpl->addPartyVote(4);
//   cpl->addPartyVote(5);
//   cpl->addPartyVote(3);
//   cpl->addPartyVote(3);
//   cpl->addPartyVote(0);
//   cpl->addPartyVote(1);
//   cpl->allocatePartySeats();
//   Party* testParty = cpl->getParties()[0];
//   EXPECT_EQ(testParty->getSeats(), 1);
// }

// TEST(ElectionFileReaderTest, ReadAndProcessCPLFile) {
//   ElectionFileReader reader;
//   reader.readFile("../../Project2/testing/CPL.csv");
//   std::vector<Candidate*> winners = reader.getWinners();
//   EXPECT_EQ(winners.size(), 3);
//   EXPECT_EQ(winners[0]->getName(), " Joe");
// }

// TEST(ElectionFileReaderTest, ReadAndProcessOPLFile) {
//   ElectionFileReader reader;
//     std::vector<std::string> filePaths = {
//     "../../repo-Team17/Project1/testing/OPL.csv"
//     };
//   reader.readFiles(filePaths);
//   std::vector<Candidate*> winners = reader.getWinners();
//   EXPECT_EQ(winners.size(), 2);
//   EXPECT_EQ(winners[0]->getName(), " Alawa");
// }

//OPL
TEST(OPLTest, ReadMultipleFilesWithConsistentHeaders) {
  OPL opl;
  std::vector<std::string> filePaths = {
    "../../repo-Team17/Project1/testing/OPL1.csv",
    // "../../Project2/testing/OPL2.csv",
    "../../repo-Team17/Project1/testing/OPL3.csv"
    };
  opl.readMultipleFiles(filePaths);
  EXPECT_EQ(opl.getNumCandidates(), 6);
  EXPECT_EQ(opl.getNumParties(), 3);
  EXPECT_EQ(opl.getNumBallots(), 15);
}

TEST(OPLTest, InconsistentHeaders) {
  OPL opl;
  std::vector<std::string> filePaths = {
    "../../repo-Team17/Project1/testing/OPL1.csv",
    "../../repo-Team17/Project1/testing/OPL3.csv",
    "../../repo-Team17/Project1/testing/MPO3.csv"
    };
  opl.readMultipleFiles(filePaths);
  EXPECT_EQ(opl.getNumCandidates(), 0); 
}

TEST(OPLTest, AggregateVotesFromMultipleFiles) {
  OPL opl;
  std::vector<std::string> filePaths = {
    "../../repo-Team17/Project1/testing/OPL1.csv",
    // "../../Project2/testing/OPL2.csv",
    "../../repo-Team17/Project1/testing/OPL3.csv"
    };
  opl.readMultipleFiles(filePaths);
  EXPECT_EQ(opl.candidateAt(0)->getVotes(), 3);
  EXPECT_EQ(opl.candidateAt(1)->getVotes(), 2);
}

TEST(OPLTest, HandleEmptyOrNonexistentFiles) {
  OPL opl;
  std::vector<std::string> badFiles = {"nonexistent1.csv", "nonexistent2.csv"};
  opl.readMultipleFiles(badFiles);
  EXPECT_EQ(opl.getNumCandidates(), 0);
}
TEST(ElectionFileReaderTest, ReadAndProcessOPLMultipleFiles) {
  ElectionFileReader reader;
  std::vector<std::string> filePaths = {
    "../../repo-Team17/Project1/testing/OPL1.csv",
    // "../../Project2/testing/OPL2.csv",
    "../../repo-Team17/Project1/testing/OPL3.csv"
    };
  reader.readFiles(filePaths);
  std::vector<Candidate*> winners = reader.getWinners();
  EXPECT_EQ(winners.size(), 2);
  EXPECT_EQ(winners[0]->getName(), " Alawa");
}
//CPL
TEST(CPLTest, ReadMultipleFilesWithConsistentHeaders) {
  CPL cpl;
  std::vector<std::string> filePaths = {
    "../../repo-Team17/Project1/testing/CPL1.csv",
    "../../repo-Team17/Project1/testing/CPL2.csv",
    "../../repo-Team17/Project1/testing/CPL3.csv"
    };
  cpl.readMultipleFiles(filePaths);
  EXPECT_EQ(cpl.getNumCandidates(), 11);
  EXPECT_EQ(cpl.getNumParties(), 6);
  EXPECT_EQ(cpl.getNumBallots(), 26);
}

TEST(CPLTest, InconsistentHeaders) {
  CPL cpl;
  std::vector<std::string> filePaths = {
    "../../repo-Team17/Project1/testing/CPL1.csv",
    "../../repo-Team17/Project1/testing/OPL2.csv",
    "../../repo-Team17/Project1/testing/MPO3.csv"
    };
  cpl.readMultipleFiles(filePaths);
  EXPECT_EQ(cpl.getNumCandidates(), 0); 
}

TEST(CPLTest, AggregateVotesFromMultipleFiles) {
  CPL cpl;
  std::vector<std::string> filePaths = {
    "../../repo-Team17/Project1/testing/CPL1.csv",
    "../../repo-Team17/Project1/testing/CPL2.csv",
    "../../repo-Team17/Project1/testing/CPL3.csv"
    };
  cpl.readMultipleFiles(filePaths);
  EXPECT_EQ(cpl.partyAt(0)->getName(), "Democratic");
  EXPECT_EQ(cpl.partyAt(0)->getVotes(), 10);
}

TEST(CPLTest, HandleEmptyOrNonexistentFiles) {
  CPL cpl;
  std::vector<std::string> badFiles = {"nonexistent1.csv", "nonexistent2.csv"};
  cpl.readMultipleFiles(badFiles);
  EXPECT_EQ(cpl.getNumCandidates(), 0);
}
TEST(ElectionFileReaderTest, ReadAndProcessCPLMultipleFiles) {
  ElectionFileReader reader;
  std::vector<std::string> filePaths = {
    "../../repo-Team17/Project1/testing/CPL1.csv",
    "../../repo-Team17/Project1/testing/CPL2.csv",
    "../../repo-Team17/Project1/testing/CPL3.csv"
    };
  reader.readFiles(filePaths);
  std::vector<Candidate*> winners = reader.getWinners();
  EXPECT_EQ(winners.size(), 3);
  EXPECT_EQ(winners[0]->getName(), " Joe");
}
// //MPO
TEST(MPOTest, ReadMultipleFilesWithConsistentHeaders) {
  MPO mpo;
  std::vector<std::string> filePaths = {
    "../../repo-Team17/Project1/testing/MPO1.csv",
    "../../repo-Team17/Project1/testing/MPO2.csv",
    "../../repo-Team17/Project1/testing/MPO3.csv"
    };
  mpo.readMultipleFiles(filePaths);
  EXPECT_EQ(mpo.getNumCandidates(), 6);
  EXPECT_EQ(mpo.getNumParties(), 3);
  EXPECT_EQ(mpo.getNumBallots(), 32);
}

TEST(MPOTest, InconsistentHeaders) {
  MPO mpo;
  std::vector<std::string> filePaths = {
    "../../repo-Team17/Project1/testing/MPO1.csv",
    "../../repo-Team17/Project1/testing/OPL2.csv",
    "../../repo-Team17/Project1/testing/CPL3.csv"
    };
  mpo.readMultipleFiles(filePaths);
  EXPECT_EQ(mpo.getNumCandidates(), 0); 
}

TEST(MPOTest, AggregateVotesFromMultipleFiles) {
  MPO mpo;
  std::vector<std::string> filePaths = {
    "../../repo-Team17/Project1/testing/MPO1.csv",
    "../../repo-Team17/Project1/testing/MPO2.csv",
    "../../repo-Team17/Project1/testing/MPO3.csv"
    };
  mpo.readMultipleFiles(filePaths);
  EXPECT_EQ(mpo.candidateAt(0)->getVotes(), 8);
  EXPECT_EQ(mpo.candidateAt(1)->getVotes(), 6);
}

TEST(MPOTest, HandleEmptyOrNonexistentFiles) {
  MPO mpo;
  std::vector<std::string> badFiles = {"nonexistent1.csv", "nonexistent2.csv"};
  mpo.readMultipleFiles(badFiles);
  EXPECT_EQ(mpo.getNumCandidates(), 0);
}
TEST(ElectionFileReaderTest, ReadAndProcessMPOMultipleFiles) {
  ElectionFileReader reader;
  std::vector<std::string> filePaths = {
    "../../repo-Team17/Project1/testing/MPO1.csv",
    "../../repo-Team17/Project1/testing/MPO2.csv",
    "../../repo-Team17/Project1/testing/MPO3.csv"
    };
  reader.readFiles(filePaths);
  std::vector<Candidate*> winners = reader.getWinners();
  EXPECT_EQ(winners.size(), 2);
  EXPECT_EQ(winners[0]->getName(), "Pike");
}
// //MV
// // TEST(MVTest, ReadMultipleFilesWithConsistentHeaders) {
// //   MV mv;
// //   std::vector<std::string> filePaths = {
// //     "../../repo-Team17/Project1/testing/MV1.csv",
// //     "../../repo-Team17/Project1/testing/MV2.csv",
// //     "../../repo-Team17/Project1/testing/MV3.csv"
// //     };
// //   mv.readMultipleFiles(filePaths);
// //   EXPECT_EQ(mv.getNumCandidates(), 2);
// //   EXPECT_EQ(mv.getNumParties(), 2);
// //   EXPECT_EQ(mv.getNumBallots(), 10);
// // }

// // TEST(MVTest, InconsistentHeaders) {
// //   MV mv;
// //   std::vector<std::string> filePaths = {
// //     "../../repo-Team17/Project1/testing/MV1.csv",
// //     "../../repo-Team17/Project1/testing/OPL2.csv",
// //     "../../repo-Team17/Project1/testing/CPL3.csv"
// //     };
// //   mv.readMultipleFiles(filePaths);
// //   EXPECT_EQ(mv.getNumCandidates(), 0); 
// // }

// // TEST(MVTest, AggregateVotesFromMultipleFiles) {
// //   MV mv;
// //   std::vector<std::string> filePaths = {
// //     "../../repo-Team17/Project1/testing/MV1.csv",
// //     "../../repo-Team17/Project1/testing/MV2.csv",
// //     "../../repo-Team17/Project1/testing/MV3.csv"
// //     };
// //   mv.readMultipleFiles(filePaths);
// //   EXPECT_EQ(mv.getCandidates().at(0)->getVotes(), 5);
// //   EXPECT_EQ(mv.getCandidates().at(1)->getVotes(), 5);
// // }

// // TEST(MVTest, HandleEmptyOrNonexistentFiles) {
// //   MV mv;
// //   std::vector<std::string> badFiles = {"nonexistent1.csv", "nonexistent2.csv"};
// //   mv.readMultipleFiles(badFiles);
// //   EXPECT_EQ(mv.getNumCandidates(), 0);
// // }
// // TEST(ElectionFileReaderTest, ReadAndProcessMVMultipleFiles) {
// //   ElectionFileReader reader;
// //   std::vector<std::string> filePaths = {
// //     "../../repo-Team17/Project1/testing/MV1.csv",
// //     "../../repo-Team17/Project1/testing/MV2.csv",
// //     "../../repo-Team17/Project1/testing/MV3.csv"
// //     };
// //   reader.readFiles(filePaths);
// //   std::vector<Candidate*> winners = reader.getWinners();
// //   EXPECT_EQ(winners.size(), 2);
// //   EXPECT_EQ(winners[0]->getName(), " Alawa");
// // }

int main(int argc, char** argv) {
  ::testing::InitGoogleTest(&argc, argv);
  return RUN_ALL_TESTS();
}