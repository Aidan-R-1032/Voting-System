We will be using our one time 2 day extension to submit on March 27 for Project Waterfall: Implementation, Testing Documentation, and Buglist (DUE Monday, March 25 at 6:00 p.m.)

# Build and Run Instructions:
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
- cd into Project1/src
- doxygen Doxyfile
- Results will then be outputted to documentation folder

# How to run tests
- cd build
- cmake ../src
- make
- ./tests
