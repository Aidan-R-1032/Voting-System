#ifndef MV_H_
#define MV_H_

#include "MPO.h"
#include <string>
#include <vector>
/**
 * @brief Class representing the Munincipal Voting System election style.
 */
class MV : public MPO {
    public: 
        MV() { this->electionType = "MV"; }
        void readMultipleFiles(std::vector<std::string> filenames) override;
};

#endif  // MV_H_
