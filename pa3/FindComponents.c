/*
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA3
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
        addArc(G, u, v);
    }

    fprintf(out, "Adjacency list representation of G:\n");
    printGraph(out, G); // print adjacency list
    //fprintf(out, "\n");

    List S = newList();
    for( int i = 1; i <= n; i++ ){
        append(S, i);
    }
    DFS(G, S);

    Graph T = transpose(G);
    DFS(T, S);

    int strong_count = 0;
    for(int i =1; i <= n; i++){
        if(getParent(T,i) == NIL){
            strong_count++;
        }
    }
    fprintf(out, "\n");
    fprintf(out, "G contains %d strongly connected components:\n", strong_count);

    List comp = newList();
    int compNum = 1;
    moveBack(S);

    while( position(S) >= 0 ){

        int x = get(S);
        prepend(comp, x);

        if( getParent(T,x) == NIL ){
            fprintf(out, "Component %d: ", compNum);
            printList(out, comp);

            clear(comp);
            compNum++;
        }
        movePrev(S);
    }
    freeList(&comp);
    freeList(&S);
    freeGraph(&G);
    freeGraph(&T);

    fclose(in);
    fclose(out);
    
    return EXIT_SUCCESS;
}