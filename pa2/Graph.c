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


#define WHITE 0
#define GRAY 1
#define BLACK 2

typedef struct GraphObj{
    List* adj; 
    int* color; 
    int* parent;
    int* distance;

    int order; // number of vertices
    int size;
    int source;
    int arcs;
} GraphObj;



// Constructors-Destructors ---------------------------------------------------

// newGraph()
Graph newGraph(int n){
    Graph G = malloc(sizeof(GraphObj));
   
    G->order = n;
    G->size = 0;  
    G->source = NIL;
    G->arcs = 0;

    G->adj = malloc((n+1) * sizeof(List));
    G->color = malloc((n+1) * sizeof(int));
    G->parent = malloc((n+1) * sizeof(int));
    G->distance = malloc((n+1) * sizeof(int));

    for( int i = 1; i <= n; i++){
        G->adj[i] = newList();
        G->color[i] = WHITE;
        G->parent[i] = NIL;
        G->distance[i] = INF;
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
        free((*pG)->distance);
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

int getSource(Graph G){
    return G->source;
}

int getParent(Graph G, int u){
    return G->parent[u];
}

int getDist(Graph G, int u){
    return G->distance[u];
}

void getPath(List L, Graph G, int u){
    if(G->source == NIL){
        return;
    }

    if( u == G->source){ //if we reached the source
        append(L,u);
    }
    else if ( G->parent[u] == NIL){ // if u is unreachable from source
        append(L, NIL);
    }
    else{ 
        getPath(L, G, G->parent[u]); 
        append(L, u);
    }
}

// Manipulation procedures ----------------------------------------------------

void makeNull(Graph G){
    for(int i = 1; i <= G->order; i ++){
        clear(G->adj[i]);
    }
    G->size = 0;
    G->arcs = 0;
    G->source = NIL;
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

void BFS(Graph G, int s){
    for(int i = 1; i <= G->order; i ++){
        G->color[i] = WHITE;
        G->distance[i] = INF;
        G->parent[i] = NIL;
    }
    G->source = s;
    G->color[s] = GRAY;
    G->distance[s] = 0;

    List Q = newList();
    append(Q, s);
    while(length(Q) > 0){
        int x = front(Q);
        deleteFront(Q);
        moveFront(G->adj[x]);
        while(position(G->adj[x]) >= 0){
            int y = get(G->adj[x]);
            if(G->color[y] == WHITE){
                G->color[y] = GRAY;
                G->distance[y] = G->distance[x] + 1;
                G->parent[y] = x;
                append(Q, y);
            }
            moveNext(G->adj[x]);
        }
        G->color[x] = BLACK;
    }
    freeList(&Q);
}


void printGraph(FILE* out, Graph G){
    for( int i = 1; i <= G->order; i++){
        fprintf(out, "%d: ", i);
        printList(out, G->adj[i]);
    }
}


