Andre Ballesteros
1996680
anballes@ucsc.edu anballes@ucsc.edu
PA5

Files submitted:

Dictionary.c
Dictionary.h
DictionaryTest.c
WordFrequency.c
Makefile
README.md

Dictionary.h:
header file for Dictionary ADT. File has function definitions

Dictionary.c:
implementation for Dictionary ADT using open addressing.


DictioanryTest.c:
Test client for the Dictionary ADT. tests the Dictioanry operations to verify correctness.

WordFrequency.c:
Main client program for the assignment pa5. Reads an input text file and parses words, converts each word to all lowercase, and uses Dictionary ADT to count word frequencies. Results are printed in insertion order "word: frequency" 

Makefile:
Builds the programs 'WordFrequency' and 'DictionaryTest' and includes targets for cleaning and running valgrind.


README: 
Lists all submitted files and briefly describes them.


Notes:

 -Program output was verified against provided sample inputs using diff and matched expected outputs.

-All programs were tested using valgrind and no memory leaks reported.
