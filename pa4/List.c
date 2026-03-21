/*
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA2
*/

//-----------------------------------------------------------------------------
// List.c
// Implementation file for List ADT
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "List.h"


// structs --------------------------------------------------------------------

// private Node type
typedef struct Node{
   ListElement data;
   struct Node* next;
   struct Node* prev;
} Node;

// private ListObj type
typedef struct ListObj{
   Node* front;
   Node* back;
   Node* cursor;
   int length;
   int index; // cursor -1 if undefined
} ListObj;

// Constructors-Destructors ---------------------------------------------------

// newList()
List newList(){
   List L = malloc(sizeof(ListObj));
   assert( L!=NULL );
   L->front = L->back = NULL;
   L->cursor = NULL;
   L->index = -1;  
   L->length = 0;
   return L;
}


// freeList()
// Frees all heap memory associated with List *pL, and sets *pL to NULL.
void freeList(List* pL){
   if(pL!=NULL && *pL!=NULL) { 
      clear(*pL);
      free(*pL);
      *pL = NULL;
   }
}


// Access functions -----------------------------------------------------------

// length()
// Returns the number of elements in L.
int length(List L){
    if( L == NULL){
        fprintf(stderr, "List Error: length(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    return L->length;
}

int position(List L){
    if( L == NULL){
        fprintf(stderr, "List Error: position(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    return L->index;
}


ListElement front(List L){
    if( L == NULL){
        fprintf(stderr, "List Error: front(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if( L->length <= 0){
        fprintf(stderr, "List Error: front(): length() <= 0\n");
        exit(EXIT_FAILURE);
    }
    return L->front->data;  
}

ListElement back(List L){
    if( L == NULL){
        fprintf(stderr, "List Error: back(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if( L->length <= 0){
        fprintf(stderr, "List Error: back(): length() <= 0\n");
        exit(EXIT_FAILURE);
    }
    return L->back->data;  
}

ListElement get(List L){
    if ( L == NULL){
        fprintf(stderr, "List Error: get(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if( L->length <= 0){
        fprintf(stderr, "List Error: get(): length() <= 0\n");
        exit(EXIT_FAILURE); 
    }
    if (L->cursor == NULL || L->index < 0){
        fprintf(stderr, "List Error: get(): cursor undefined\n");
        exit(EXIT_FAILURE); 
    } 
    return L->cursor->data;
}


// bool equals( List A, List B){
//     if (A == NULL || B == NULL){ // empty check
//         fprintf(stderr, "List Error: equals(): NULL List reference\n");
//         exit(EXIT_FAILURE);
//     }
//     if (A->length != B->length){ // length check
//         return false;
//     }
//     Node* x = A->front;
//     Node* y = B->front;

//     while ( x && y){
//         if (x->data != y->data) return false;
//         x = x->next;
//         y = y->next;
//     }
//     return true;
// }


// Manipulation procedures ----------------------------------------------------

//clear()
void clear(List L){
    if ( L == NULL){
        fprintf(stderr, "List Error: clear(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }

    while ( L->length > 0 ){
        deleteFront(L);
    }
    L->cursor = NULL;
    L->index = -1;

}

// set()
// Overwrites the cursor element's data with x. Pre: length()>0, position()>=0
void set(List L, ListElement x){
    if ( L == NULL){
        fprintf(stderr, "List Error: set(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if( L->length <= 0){
        fprintf(stderr, "List Error: set(): empty List\n");
        exit(EXIT_FAILURE); 
    }
    if (L->cursor == NULL || L->index < 0){
        fprintf(stderr, "List Error: set(): cursor undefined\n");
        exit(EXIT_FAILURE); 
    } 
    L->cursor->data = x;
}

void moveFront(List L){
    if( L == NULL){
        fprintf(stderr, "List Error: moveFront(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if( L->length > 0){
        L->cursor = L->front;
        L->index = 0;
    }
}

void moveBack(List L){
    if( L == NULL){
        fprintf(stderr, "List Error: moveBack(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if( L->length > 0){
        L->cursor = L->back;
        L->index = L->length - 1;
    }
}

void movePrev(List L){
    if( L == NULL){
        fprintf(stderr, "List Error: movePrev(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if(L->cursor == NULL) return;


    if( L->cursor == L->front){
        L->cursor = NULL;
        L->index = -1;
    }
    else{
        L->cursor = L->cursor->prev;
        L->index--;
    }
}

void moveNext(List L){
    if( L == NULL){
        fprintf(stderr, "List Error: moveNext(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if(L->cursor == NULL) return;


    if( L->cursor == L->back){
        L->cursor = NULL;
        L->index = -1;
    }
    else{
        L->cursor = L->cursor->next;
        L->index++;
    }
}

void prepend(List L, ListElement data){
    if( L == NULL){
        fprintf(stderr, "List Error: prepend(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    Node* N = malloc(sizeof(Node));
    assert(N!=NULL);
    N->data = data;
    N->prev = NULL;
    N->next = NULL;
    if( L->length == 0){
        L->front = L->back = N;
    }
    else{
        N->next = L->front;
        L->front->prev = N;
        L->front = N;
        if(L->cursor != NULL){
            L->index++;
        }
    }
    L->length++;
}



void append(List L, ListElement data){
    if( L == NULL){
        fprintf(stderr, "List Error: append(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    Node* N = malloc(sizeof(Node));
    assert(N!=NULL);
    N->data = data;
    N->prev = NULL;
    N->next = NULL;
    if( L->length == 0){
        L->front = L->back = N;
    }
    else{
        N->prev = L->back;
        L->back->next = N;
        L->back = N;
    }
    L->length++;
}

void insertBefore(List L, ListElement data){
    if( L == NULL){
        fprintf(stderr, "List Error: insertBefore(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if( L->length <= 0){
        fprintf(stderr, "List Error: insertBefore(): empty List\n");
        exit(EXIT_FAILURE); 
    }
    if (L->cursor == NULL || L->index < 0){
        fprintf(stderr, "List Error: insertBefore(): cursor undefined\n");
        exit(EXIT_FAILURE); 
    }
    if (L->cursor == L->front){
        prepend(L, data);
        return;
    }

    Node* N = malloc(sizeof(Node));
    assert(N!=NULL);
    N->data = data;
    
    Node* C = L->cursor;
    N->prev = C->prev;
    N->next = C;
    C->prev->next = N;
    C->prev = N;

    L->index++;
    L->length++;
    
}

void insertAfter(List L, ListElement data){
    if( L == NULL){
        fprintf(stderr, "List Error: insertAfter(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if( L->length <= 0){
        fprintf(stderr, "List Error: insertAfter(): empty List\n");
        exit(EXIT_FAILURE); 
    }
    if (L->cursor == NULL || L->index < 0){
        fprintf(stderr, "List Error: insertAfter(): cursor undefined\n");
        exit(EXIT_FAILURE); 
    }
    if (L->cursor == L->back){
        append(L, data);
        return;
    }

    Node* N = malloc(sizeof(Node));
    assert(N!=NULL);
    N->data = data;
    
    Node* C = L->cursor;
    N->next = C->next;
    N->prev = C;
    C->next->prev = N;
    C->next = N;
    L->length++;
    
}

void deleteFront(List L ){
    if (L == NULL){
        fprintf(stderr, "List Error: deleteFront(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if( L->length <= 0){
        fprintf(stderr, "List Error: deleteFront(): empty List\n");
        exit(EXIT_FAILURE);
    }

    Node* N = L->front;

    if (L->cursor == N){
        L->cursor = NULL;
        L->index = -1;
    }
    else if (L->cursor != NULL){
    L->index--; // shift index left if cursor defined
    }

    if( L->length == 1){ 
        L->front = L->back = NULL;
    }
    else{
        L->front = N->next; // update front
        L->front->prev = NULL;
    }
    L->length--;
    free(N);
}

void deleteBack(List L ){
    if (L == NULL){
        fprintf(stderr, "List Error: deleteBack(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if( L->length <= 0){
        fprintf(stderr, "List Error: deleteBack(): empty List\n");
        exit(EXIT_FAILURE);
    }

    Node* N = L->back;

    if (L->cursor == N){ // if cursor at back
        L->cursor = NULL;
        L->index = -1;
    }
    if ( L->length == 1){ 
        L->front = L->back = NULL;
    }
    else{
        L->back = N->prev; // update back
        L->back->next = NULL;
    }
    L->length--;
    free(N);
}

void delete(List L){
    if (L == NULL){
        fprintf(stderr, "List Error: delete(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if( L->length <= 0){
        fprintf(stderr, "List Error: delete(): empty List\n");
        exit(EXIT_FAILURE);
    }
    if (L->cursor == NULL || L->index < 0){
        fprintf(stderr, "List Error: delete(): cursor undefined\n");
        exit(EXIT_FAILURE); 
    }

    Node* N = L->cursor;

    if (N == L->front){
        deleteFront(L);
        return;
    }
    else if (N == L->back){
        deleteBack(L);
        return;
    }

    N->prev->next = N->next;
    N->next->prev = N->prev;

    L->length--;
    free(N);

    L->cursor = NULL;
    L->index = -1;
}


// Other Functions ------------------------------------------------------------

// void printList(FILE* out, List L){
//     if ( L == NULL){
//         fprintf(stderr, "List Error: printList(): NULL List reference\n");
//         exit(EXIT_FAILURE);
//     }
//     fprintf(out, "(");
//     Node* N = L->front;
//     while ( N != NULL){
//         fprintf(out, "%d", N->data);
//         if( N->next != NULL ) fprintf(out, ", ");
//         N = N->next;
//     }
//     fprintf(out, ")\n");

// }

List copyList(List L){
    if (L == NULL){
        fprintf(stderr, "List Error: copyList(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    List X = newList();
    Node* N = L->front;
    while (N){
        append(X,N->data);
        N = N->next;
    }
    return X;
}

List join(List A, List B){
    if( A == NULL || B == NULL){
        fprintf(stderr, "List Error: join(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    List C = newList();
    Node* a = A->front;
    while(a){
        append(C, a->data);
        a = a->next;
    }
    Node* b = B->front;
    while(b){
        append(C, b->data);
        b = b->next;
    }
    return C;
}

List split(List L){
    if( L == NULL){
        fprintf(stderr, "List Error: split(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    if(L->length <= 0){
        fprintf(stderr, "List Error: split(): empty List\n");
        exit(EXIT_FAILURE);
    }
    if(L->cursor == NULL || L->index < 0){
        fprintf(stderr, "List Error: split(): cursor undefined\n");
        exit(EXIT_FAILURE);
    }
    List S = newList();

    //remove everything before cursor, keep cursor elt in L
    while(L->index > 0){
        append(S, front(L));
        deleteFront(L);
    }
    return S;
}