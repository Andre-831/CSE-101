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


#define WHITE 0
#define GRAY 1
#define BLACK 2

typedef struct GraphObj{
    List* adj; 
    int* color; 
    int* parent;
    int* discover;
    int* finish;

    int order; // number of vertices
    int size; // number of  underiected edges
    int arcs; // number of directed edges
} GraphObj; 



// Constructors-Destructors ---------------------------------------------------

// newGraph()
Graph newGraph(int n){
    Graph G = malloc(sizeof(GraphObj));
   
    G->order = n;
    G->size = 0;  
    G->arcs = 0;

    G->adj = malloc((n+1) * sizeof(List));
    G->color = malloc((n+1) * sizeof(int));
    G->parent = malloc((n+1) * sizeof(int));
    G->discover = malloc((n+1) * sizeof(int));
    G->finish = malloc((n+1) * sizeof(int));


    for( int i = 1; i <= n; i++){
        G->adj[i] = newList();
        G->color[i] = WHITE;
        G->parent[i] = NIL;
        G->discover[i] = UNDEF;
        G->finish[i] = UNDEF;
    }
    return G;

}


// freeGraph()
// Frees all heap memory associated with Graph *pG, and sets *pG to NULL.
void freeGraph(Graph* pG){

   if(pG!=NULL && *pG!=NULL) { 
        for( int i = 1; i <= (*pG)->order; i++){
            freeList(&((*pG)->adj[i]));
        }
        free((*pG)->adj);
        free((*pG)->color);
        free((*pG)->parent);
        free((*pG)->discover);
        free((*pG)->finish);
        free(*pG);
        *pG = NULL;
   }
}

// access functions -----------------------------------------------------------

// getOrder()
int getOrder(Graph G){
    return G->order;
}

int getNumEdges(Graph G){
    return G->size;
}

int getNumArcs(Graph G){
    return G->arcs;
}


int getParent(Graph G, int u){
    return G->parent[u];
}

int getDiscover(Graph G, int u){
    if( G == NULL ){
        fprintf(stderr, "Graph Error: getDiscover(): NULL Graph reference\n");
        exit(EXIT_FAILURE);
    }
    if( u < 1 || u > G->order ){
        fprintf(stderr, "Graph Error: getDiscover(): u out of bounds\n");
        exit(EXIT_FAILURE);
    }
    return G->discover[u];
}

int getFinish(Graph G, int u){
    if( G == NULL ){
        fprintf(stderr, "Graph Error: getFinish(): NULL Graph reference\n");
        exit(EXIT_FAILURE);
    }
    if( u < 1 || u > G->order ){
        fprintf(stderr, "Graph Error: getFinish(): u out of bounds\n");
        exit(EXIT_FAILURE);
    }
    return G->finish[u];
}

// Manipulation procedures ----------------------------------------------------

void makeNull(Graph G){
    for(int i = 1; i <= G->order; i ++){
        clear(G->adj[i]);
        G->color[i] = WHITE;
        G->parent[i] = NIL;
        G->discover[i] = UNDEF;
        G->finish[i] = UNDEF;
    }
    G->size = 0;
    G->arcs = 0;
}

void addEdge(Graph G, int u, int v){
    addArc(G, u, v);
    addArc(G, v, u);
    G->size++;
    G->arcs -= 2; // since addArc increments arcs twice
}

void addArc(Graph G, int u, int v){
    List L = G->adj[u];
    moveFront(L);
    while( position(L) != -1 && get(L) < v ){ // find correct position
        moveNext(L);
    }

    // avoid duplicates
    if(position(L) != -1 && get(L) == v){
        return;
    }

    if (position(L) == -1){
        append(L, v);
    }
    else{
        insertBefore(L, v);
    }
    G->arcs++;
}


void DFS(Graph G, List S){
    if(G == NULL){
        fprintf(stderr, "Graph Error: DFS(): NULL Graph reference\n");
        exit(EXIT_FAILURE);
    }
    if(S == NULL){
        fprintf(stderr, "Graph Error: DFS(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if( getOrder(G) != length(S) ){
        fprintf(stderr, "Graph Error: DFS(): order and length of S not equal\n");
        exit(EXIT_FAILURE);
    }

    for( int i =1; i <= G->order; i++ ){
        G->color[i] = WHITE;
        G->parent[i] = NIL;
        G->discover[i] = UNDEF;
        G->finish[i] = UNDEF;
    }
    int time = 0;

    List order = copyList(S);
    clear(S);

    void Visit(int x){
        G->color[x] = GRAY;
        G->discover[x] = ++time;
        List adj = G->adj[x];
        moveFront(adj);
         while( position(adj) >= 0 ){
            int y = get(adj);
            if( G->color[y] == WHITE){
                G->parent[y] = x;
                Visit(y);
        }
        moveNext(adj);
    }
        G->color[x] = BLACK;
        G->finish[x] = ++time;
        prepend(S, x); //decreasing finish time
    }

    moveFront(order);
    while( position(order) >= 0 ){
        int x = get(order);
        if( G->color[x] == WHITE ){
            Visit(x);
        }
        moveNext(order);
    }
    freeList(&order);
}

Graph copyGraph(Graph G){
    if( G == NULL ){
        fprintf(stderr, "Graph Error: copyGraph(): NULL Graph reference\n");
        exit(EXIT_FAILURE);
    }
    Graph copy = newGraph(G->order);
    for( int i = 1; i <= G->order; i++){
        List adj = G->adj[i];
        moveFront(adj);
        while( position(adj) >= 0 ){
            int v = get(adj);
            addArc(copy, i, v);
            moveNext(adj);
        }
    }
    return copy;
}

Graph transpose(Graph G){
    if(G == NULL){
        fprintf(stderr, "Graph Error: transpose(): NULL Graph reference\n");
        exit(EXIT_FAILURE);
    }
    Graph T = newGraph(G->order);

    for(int i = 1; i <= G->order; i++){ // for every arc i to v in G, add arc v to i in T
        List adj = G->adj[i];
        moveFront(adj);
        while(position(adj) >= 0){
            int v = get(adj);
            addArc(T,v, i);
            moveNext(adj);
        }
    }
    return T;
}



void printGraph(FILE* out, Graph G){
    for( int i = 1; i <= G->order; i++){
        fprintf(out, "%d: ", i);
        printList(out, G->adj[i]);
    }
}


