Andre Ballesteros 
1996680 anballes@ucsc.edu
PA1

Files submitted:

List.h 
List.c 
ListTest.c 
Words.c 
Makefile
README.md 


List.h: 

header file for List ADT. File has function definitions



List.c: 

implementation for List ADT using doubly linked list.



istTest.c: 

Test client for the List ADT. Tests the ADT operations to verify theyre working
correctly.



Words.c:

Main program for the assignemnt.  Reads an input file, extracts unique words, and uses the List ADT to indirectly sort them alphabetically before writing results to output file.



Makefile:

Builds the programs "Words" and "ListTest" and includes targets for cleaning and running valgrind.


Readme.md:

Lists all submitted files and briefly describes them.


Notes:
Program was tested against provided in1-in and out1-ut4 files using diff command.  
Words.c follows the project specification: the word array is not sorted directly; instead, a List of indices is built using insertion-sort logic.