
Andre Ballesteros
1996680 anballes@ucsc.edu
PA8

Files submitted:

Dictionary.h
Dictionary.cpp
DictionaryTest.cpp
Words.cpp
Makefile
README.md

Dictionary.h:

Header file for the Dictionary ADT. File has function definitions

Dictionary.cpp:

Implementation of the Dictionary ADT using a RBT.

DictionaryTest.cpp:

Test client for the Dictionary ADT. Tests operations to verify correctness.

Words.cpp:

One of the client programs for the assignment. Reads an input file, extracts words, and stores them in the Dictionary ADT. The Dictionary is used to keep the words in sorted order by key and writes the results to the output file.

WordFrequency.c:

The second client program for the assignment pa8. Reads an input text file and parses words, converts each word to all lowercase, and uses Dictionary ADT to count word frequencies. Results are printed in insertion order "word: frequency" 

Makefile:

Builds the programs "Words" and "DictionaryTest" and includes targets for cleaning and running valgrind.


README.md:

Lists all submitted files and briefly describes them.

Notes:
Programs were tested using the provided input and output files with the diff command to verify correctness.

