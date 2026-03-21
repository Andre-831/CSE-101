/*
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA2
*/
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "Graph.h"

int main(int argc, char* argv[]){
    if( argc != 3 ){
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    FILE* in = fopen(argv[1], "r");
    if( in == NULL ){
        fprintf(stderr, "Unable to open file %s for reading\n", argv[1]);
        exit(EXIT_FAILURE);
    }

    FILE* out = fopen(argv[2], "w");
    if( out == NULL ){
        fprintf(stderr, "Unable to open file %s for writing\n", argv[2]);
        exit(EXIT_FAILURE);
    }


    int n; 

    if( fscanf(in, "%d", &n) != 1 ){
        fprintf(stderr, "Invalid input format\n");
        exit(EXIT_FAILURE);
    }

    Graph G = newGraph(n);

    int u, v;
    while( fscanf(in, "%d %d", &u, &v) == 2 ){
        if( u == 0 && v == 0 ) break;
        addEdge(G, u, v);
    }

    printGraph(out, G); // print adjacency list
    //fprintf(out, "\n");

    while( fscanf(in, "%d %d", &u, &v) == 2 ){
        if( u == 0 && v == 0 ) break;
        BFS(G, u);

        int dist = getDist(G, v);
        if( dist == INF ){
            fprintf(out, "\n");
            fprintf(out, "The distance from %d to %d is infinity\n", u, v);
            fprintf(out, "No %d-%d path exists\n", u, v);
        }
        else{
            fprintf(out, "\n");
            fprintf(out, "The distance from %d to %d is %d\n", u, v, dist);
            fprintf(out, "A shortest %d-%d path is: ", u, v);

            List path = newList();
            getPath(path, G, v);
            printList(out, path);

            //fprintf(out, "\n");

            freeList(&path);
            
        }   

    }

    freeGraph(&G);
    fclose(in);
    fclose(out);

    return EXIT_SUCCESS;
}