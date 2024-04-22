# Build and Run Instructions:
- cd to Project you want to access (cd Project1 or cd Project2)
- mkdir build
- cd build
- cmake ../src
- make
- ./VotingSystem

From there the program will prompt you to enter:
1 For UI input
2 For Terminal input

NOTE: If not on CSElab machines physically or through VOLE, 1 will not work via SSH unless special permissions are setup


# How-To Doxygen:
- cd into Project1/src or cd into Project2/src
- doxygen Doxyfile
- Results will then be outputted to documentation folder

# How to run tests
- cd build
- cmake ../src
- make
- ./tests

# Audit file location
- Audit files will be located in the build directory where the executables are with format results[electiontype][month/day/year/time]