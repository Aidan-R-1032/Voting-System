
#include "../src/IElectionDataType.h"
#include "gtest/gtest.h"

class IElectionDataTypeTest : public ::testing::Test {
 public:
  void SetUp() {
    // code here will execute just before the test ensues
    IElectionDataType* election = new IElectionDataType();
  }
};
