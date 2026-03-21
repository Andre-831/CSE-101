

Andre Ballesteros
1996680
anballes@ucsc.edu anballes@ucsc.edu
PA2

Files submitted:

List.c
List.h
Graph.c 
Graph.h
GraphTest.c
FindPath.c
Makefile
README.md

List.h:
header file for List ADT. File has function definitions

List.c:
implementation for List ADT using doubly linked list.

Graph.h:
Header file for the Graph ADT. File has function definitions

Graph.c:
Implementation of the Graph ADT using an adjacency list

GraphTest.c:
Test client for the Graph ADT. tests all the graph operations to verify correctness.

FindPath.c:
Main client program for the assignment. Reads a graph and query pairs from an input file, prints the adjacency list, runs BFS for each query, and outputs shortest path info according to assignment. 

Makefile:
Builds the programs 'FindPath' and 'GraphTest' and includes targets for cleaning and running valgrind.


README: 
Lists all submitted files and briefly describes them.


Notes:

 -Program output was verified against provided sample inputs using diff and matched expected outputs.

-All programs were tested using valgrind and no memory leaks reported.
