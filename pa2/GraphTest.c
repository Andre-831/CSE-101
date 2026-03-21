//-----------------------------------------------------------------------------
//
// GraphClient.c
// 
// This is a fancy test client that calculates the Radius and Diameter of 
// the graph defined on lines 39-52, along with its Central and Peripheral 
// vertices.  The definitions of these terms at:
// 
//    http://en.wikipedia.org/wiki/Distance_(graph_theory)
// 
// Place this file in a directory with copies of your List.c, List.h, Graph.c, 
// Graph.h and an appropriate Makefile, then compile and run. The output 
// is contained in the file GraphClientOut.
//
// The graph encoding below is the same as that to be used in FindPath.c
// The first integer (100) gives the number of vertices in the graph, and
// the subsequent pairs of positive integers (77, 86, etc.) give the edges.
// Input is terminated by a pair of zeros.
// 
// This program does not exercise all functions in your Graph ADT, but it 
// does a pretty good job of testing BFS().  If your output differs from 
// GraphClientOut, you have a logical problem in either your Graph or List ADT.
// 
// Remember you are required to submit a file named GraphTest.c with pa4 that
// exercises your Graph functions.  Do not submit this file.
//
//-----------------------------------------------------------------------------
/*
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA2

built of GraphClient.c provided in examples
*/
#include <stdio.h>
#include <stdlib.h>
#include "Graph.h"

int main(int argc, char* argv[]){
   int u, v, s, max, min, d, n, offset;
   List  C = newList(); // central vertices 
   List  P = newList(); // peripheral vertices 
   List  E = newList(); // eccentricities 

   // encoded graph 
   char graphData[] = "100 77 86 20 18 4 44 16 13 64 73 21 41 82 100 100 65 74 92 "
                      "60 96 97 90 64 89 99 64 7 23 3 53 17 66 76 67 21 68 78 93 "
                      "50 31 63 94 50 45 23 20 65 72 3 4 87 24 25 33 44 5 37 87 87 "
                      "18 65 31 31 1 84 3 80 16 64 52 84 56 56 86 83 49 72 67 90 8 "
                      "22 96 51 73 71 62 36 62 92 43 19 34 84 17 75 91 35 82 29 33 "
                      "25 23 65 89 92 58 31 22 71 33 34 10 30 24 27 44 26 8 99 56 "
                      "25 40 47 12 69 84 2 11 43 59 99 23 34 1 3 39 42 43 87 6 50 "
                      "55 83 92 62 53 90 15 69 31 45 24 34 45 8 45 8 21 98 36 50 19 "
                      "21 71 82 1 77 65 55 15 73 28 85 5 37 49 96 3 37 84 90 81 94 "
                      "98 90 73 98 97 89 34 80 66 70 30 26 2 20 59 5 66 74 22 80 76 "
                      "62 32 62 61 50 16 52 73 69 4 97 81 46 90 30 11 94 25 83 64 65 "
                      "62 12 39 28 50 30 84 72 68 38 52 43 65 60 81 8 4 82 34 55 10 "
                      "44 41 57 61 9 10 14 15 48 49 54 55 79 80 88 89 95 96 75 63 "
                      "78 79 0 0";
   char* data = graphData;

   // Build graph G
   sscanf(data, " %d%n", &n, &offset); 
   Graph G = newGraph(n);
   data += offset;
   while( sscanf(data, " %d %d%n", &u, &v, &offset)==2 ){
      if( u*v==0 ) break;
      addEdge(G, u, v);
      data += offset;
   }

   // Print adjacency list representation of G
   printGraph(stdout, G);

   // Calculate the eccentricity of each vertex 
   for(s=1; s<=n; s++){
      BFS(G, s);
      max = getDist(G, 1);
      for(v=2; v<=n; v++){
         d = getDist(G, v);
         max = ( max<d ? d : max );
      }
      append(E, max);
   }

   // Determine the Radius and Diameter of G, as well as the Central and 
   // Peripheral vertices.
   append(C, 1);
   append(P, 1);
   min = max = front(E);
   moveFront(E);
   moveNext(E);
   for(v=2; v<=n; v++){
      d = get(E);
      if( d==min ){
         append(C, v);
      }else if( d<min ){
         min = d;
         clear(C);
         append(C, v);
      }
      if( d==max ){
         append(P, v);
      }else if( d>max ){
         max = d;
         clear(P);
         append(P, v);
      }
      moveNext(E);
   }

   // Print results 
   printf("\n");
   printf("Radius = %d\n", min);
   printf("Central vert%s: ", length(C)==1?"ex":"ices");
   printList(stdout, C);
   printf("\n");
   printf("Diameter = %d\n", max);
   printf("Peripheral vert%s: ", length(P)==1?"ex":"ices");
   printList(stdout, P);
   printf("\n");

   printf("Order of G( num vertices)= %d\n", getOrder(G));
   printf("edges = %d\n", getNumEdges(G));

   printf("test makeNull\n");
   makeNull(G);

   printf("Size of G after makeNull (edges) = %d\n", getNumEdges(G));
   printGraph(stdout, G);


   //add back to graph
   printf("adding back to graph\n");
   addEdge(G,1,2);
   addEdge(G,1,3);
   addEdge(G,2,4);
   addArc(G,4,5);
   printGraph(stdout, G);

   printf(" undirected edges  = %d\n", getNumEdges(G));
   printf(" directed edges  = %d\n\n", getNumArcs(G));

   printf("Testing BFS, source, parents, distance.\n");

   BFS(G, 1);
   printf("Source after BFS(1) = %d (should be 1)\n", getSource(G));

   printf("dist(1,1)=%d (should be 0)\n", getDist(G, 1));
   printf("dist(1,4)=%d (should be 2)\n", getDist(G, 4));
   printf("parent(4)=%d (should be 2)\n", getParent(G, 4));

   List L = newList();
   getPath(L, G, 4);
   printf("Path 1 to 4: ");
   printList(stdout, L);   // should be (1, 2, 4)

   List L2 = newList();
   getPath(L2, G, 6);
   printf("Path 1 to 6 (should be NIL or empt): ");
   printList(stdout, L2);
   printf("dist(1,6)=%d (should be INF)\n\n", getDist(G, 6));
   freeList(&L);
   freeList(&L2);

   printf("testsing adjaceny list ordering\n");
   addEdge(G,1,5);
   addEdge(G,1,4);
   addEdge(G,1,6);

   //testing duplicates
   addEdge(G,1,6);
   printGraph(stdout, G);
   



   // Free objects 
   freeList(&C);
   freeList(&P);
   freeList(&E);
   freeGraph(&G);

   return(0);
}