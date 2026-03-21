Andre Ballesteros
1996680
anballes@ucsc.edu anballes@ucsc.edu
PA6

Files submitted:

List.cpp
List.h
ListTest.cpp
Shuffle.cpp
Makefile
README.md

List.h:
header file for List ADT. File has function definitions

List.cpp:
implementation for List ADT using open addressing.


DictioanryTest.cpp:
Test client for the List ADT. tests the List operations to verify correctness.

Shuffle.cpp:
Main client program for the assignment pa6. Takes one command line argument n (deck size) and uses the List ADT to simulate a perfect shuffle on decks of size 1 through n.

Makefile:
Builds the programs 'Shuffle' and 'ListTest' and includes targets for cleaning and running valgrind.


README: 
Lists all submitted files and briefly describes them.


Notes:

 -Program output was verified against provided sample inputs using diff and matched expected outputs.

-All programs were tested using valgrind and no memory leaks reported.
