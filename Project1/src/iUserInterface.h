#ifndef IUSERINTERFACE_H_
#define IUSERINTERFACE_H_

#include <string>

/**
 * @class iUserInterface
 * @brief Interface for user interface classes.
 */
class iUserInterface {
public:
    virtual ~iUserInterface() {}
    virtual std::string getFileName() const = 0;
    virtual void display() const = 0;
};

#endif // IUSERINTERFACE_H_
