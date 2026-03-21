/*
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA4
*/

//-----------------------------------------------------------------------------
// matrix.c
// Implementation file for Matrix ADT
//-----------------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "Matrix.h"
#include "List.h"

typedef struct EntryObj{
    int col;
    double value;
} EntryObj;

typedef EntryObj* Entry;

typedef struct MatrixObj{
    int n; // dimension of square matrix
    int nonZero; // number of non zero entries
    List* row; 
} MatrixObj;

double vectorDot(List P, List Q){

    double sum = 0.0;
    if(P == NULL || Q == NULL){
        fprintf(stderr, "Matrix Error: vectorDot(): NULL List reference\n");
        exit(EXIT_FAILURE);
    }
    moveFront(P);
    moveFront(Q);
    while(position(P) >= 0 && position(Q) >= 0){
        Entry p = (Entry)get(P);
        Entry q = (Entry)get(Q);
        if( p->col == q->col){
            sum += p->value * q->value;
            moveNext(P);
            moveNext(Q);
        }
        else if( p->col < q->col){
            moveNext(P);
        }
        else{
            moveNext(Q);
        }
    }
    return sum;
}

Matrix newMatrix(int n){
    Matrix M = malloc(sizeof(MatrixObj));
    assert(M!=NULL);
    M->n = n;
    M->nonZero = 0;
    M->row = malloc((n+1) * sizeof(List));

    for(int i =1; i <= n; i++){
        M->row[i] = newList();
    }
    return M;
}

void freeMatrix(Matrix* pM){
    if(pM != NULL && *pM != NULL){
        Matrix M = *pM;
        
        for( int i = 1; i <=M->n; i++){
            moveFront(M->row[i]);
            while( position(M->row[i]) >= 0){
                Entry E = get(M->row[i]);
                free(E);
                moveNext(M->row[i]);
            }
            clear(M->row[i]);
            freeList(&(M->row[i]));
        }
        free(M->row);
        free(M);
        *pM = NULL;
    }
}

int dimension(Matrix M){
    if( M == NULL){
        fprintf(stderr, "Matrix Error: dimension(): NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    return M->n;
}

int numNonZero(Matrix M){
    if( M == NULL){
        fprintf(stderr, "Matrix Error: numNonZero(): NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    return M->nonZero;
}

bool equals(Matrix A, Matrix B){
    if( A == NULL || B == NULL){
        fprintf(stderr, "Matrix Error: equals(): NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    if (A->n != B->n) return false;
    if (A->nonZero != B->nonZero) return false;

    for(int i = 1; i <= A->n; i++){
        if( length(A->row[i]) != length(B->row[i]) ) return false;
        moveFront(A->row[i]);
        moveFront(B->row[i]);

        while( position(A->row[i]) >= 0 && position(B->row[i]) >= 0 ){
            Entry a = get(A->row[i]);
            Entry b = get(B->row[i]);
            if( a->col != b->col || a->value != b->value ) return false;
            moveNext(A->row[i]);
            moveNext(B->row[i]);
        }
    }

    return true;
}

// Manipulation procedures ----------------------------------------------------

void makeZero(Matrix M){
    if( M == NULL){
        fprintf(stderr, "Matrix Error: makeZero(): NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    for(int i =1; i <= M->n; i++){
        moveFront(M->row[i]);
        while( position(M->row[i]) >= 0){
            Entry E = (Entry)get(M->row[i]);
            free(E);
            moveNext(M->row[i]);
        }
        clear(M->row[i]);

    }
    M->nonZero = 0;
}

void changeEntry(Matrix M, int i, int j, double x){
    if ( M == NULL){
        fprintf(stderr, "Matrix Error: changeEntry(): NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    if( i < 1 || i > M->n || j < 1 || j > M->n){
        fprintf(stderr, "Matrix Error: changeEntry(): Index out of bounds\n");
        exit(EXIT_FAILURE);
    }
    List row = M->row[i];
    moveFront(row);
    while( position(row) >= 0 ){ //keep row sorted
        Entry E = (Entry)get(row);
        if( E->col >=j ) break;
        moveNext(row);
    }
    if (position(row) >= 0){
        Entry E = (Entry)get(row);
        if( E->col == j ){ //entry at (i,j) exists
            if( x == 0.0){
                free(E);
                delete(row);
                M->nonZero--;
            }
            else{
                E->value = x;
            }
            return;
        }

    }
    if(x == 0.0) return; //entry doesn't exist at col j
    
    Entry N = malloc(sizeof(EntryObj));
    assert(N!=NULL);
    N->col = j;
    N->value = x;
    if( length(row) == 0){ // empty row
        append(row, N);
        M->nonZero++;
        return;
    }
    if( position(row) < 0 ){ // if at end of list   
        append(row, N);
        M->nonZero++;
        return;
    }
    // insert before cursor
    else{
        insertBefore(row, N);
        M->nonZero++;
        return;
    }
}

// Matrix Arithmetic operations -----------------------------------------------

Matrix copy(Matrix A){
    if( A == NULL ){
        fprintf(stderr, "Matrix Error: copy(): NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    Matrix C = newMatrix(A->n);
    for(int i = 1; i <= A->n; i++){
        moveFront(A->row[i]);
        while( position(A->row[i]) >= 0 ){
            Entry E = (Entry)get(A->row[i]);
            changeEntry(C, i, E->col, E->value);
            moveNext(A->row[i]);
        }
    }
    return C;
}

Matrix transpose(Matrix A){
    if( A == NULL){
        fprintf(stderr, "Matrix Error: transpose(): NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    Matrix T = newMatrix(A->n);

    for(int i = 1; i <= A->n; i++){
        moveFront(A->row[i]);
        while( position(A->row[i]) >= 0){
            Entry E = (Entry)get(A->row[i]);
            changeEntry(T, E->col, i, E->value); //swap row and col
            moveNext(A->row[i]);
        }

    }
    return T;
}

Matrix scalarMult(double x, Matrix A){
    if(A == NULL){
        fprintf(stderr, "Matrix Error: scalarMult(): NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    Matrix S = newMatrix(A->n);
    for(int i = 1; i <= A->n; i++){
        moveFront(A->row[i]);
        while( position(A->row[i]) >= 0){
            Entry E = (Entry)get(A->row[i]);
            changeEntry(S, i, E->col, x * E->value);
            moveNext(A->row[i]);
        }
    }
    return S;
}

Matrix sum(Matrix A, Matrix B){
    if( A == NULL || B == NULL){
        fprintf(stderr, "Matrix Error: sum(): NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    if( A->n != B->n){
        fprintf(stderr, "Matrix Error: sum(): Matrix dimensions do not match\n");
        exit(EXIT_FAILURE);
    }
    if(A == B) return scalarMult(2.0, A);

    Matrix S = newMatrix(A->n);

    for(int i = 1; i <= A->n; i++){
        List rowA = A->row[i];
        List rowB = B->row[i];
        moveFront(rowA);
        moveFront(rowB);

        while(position(rowA) >= 0 && position(rowB) >= 0){
            Entry a = (Entry)get(rowA);
            Entry b = (Entry)get(rowB);
            if( a->col == b->col){
                double val = a->value + b->value;
                if( val != 0.0){
                    changeEntry(S, i, a->col, val);
                }
                moveNext(rowA);
                moveNext(rowB);
            }
            else if( a->col < b->col){
                changeEntry(S, i, a->col, a->value);
                moveNext(rowA);
            }
            else{
                changeEntry(S, i, b->col, b->value);
                moveNext(rowB);
            }
        }

        while(position(rowA) >= 0){ //remaining entries in A
            Entry a = (Entry)get(rowA);
            changeEntry(S, i, a->col, a->value);
            moveNext(rowA);
        }
        while(position(rowB) >= 0){ //remaining entries in B
            Entry b = (Entry)get(rowB);
            changeEntry(S, i, b->col, b->value);
            moveNext(rowB);
        }
    }
    return S;
}

Matrix diff(Matrix A, Matrix B){
if( A == NULL || B == NULL){
        fprintf(stderr, "Matrix Error: diff(): NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    if( A->n != B->n){
        fprintf(stderr, "Matrix Error: diff(): Matrix dimensions do not match\n");
        exit(EXIT_FAILURE);
    }

    Matrix D = newMatrix(A->n);

    for(int i = 1; i <= A->n; i++){
        List rowA = A->row[i];
        List rowB = B->row[i];
        moveFront(rowA);
        moveFront(rowB);

        while(position(rowA) >= 0 && position(rowB) >= 0){
            Entry a = (Entry)get(rowA);
            Entry b = (Entry)get(rowB);
            if( a->col == b->col){
                double val = a->value - b->value;
                if( val != 0.0){
                    changeEntry(D, i, a->col, val);
                }
                moveNext(rowA);
                moveNext(rowB);
            }
            else if( a->col < b->col){ //a - 0 
                changeEntry(D, i, a->col, a->value);
                moveNext(rowA);
            }
            else{ //0 - b
                changeEntry(D, i, b->col, -b->value);
                moveNext(rowB);
            }
        }

        while(position(rowA) >= 0){ //remaining entries in A, a-0
            Entry a = (Entry)get(rowA);
            changeEntry(D, i, a->col, a->value);
            moveNext(rowA);
        }
        while(position(rowB) >= 0){ //remaining entries in B,  0-b
            Entry b = (Entry)get(rowB);
            changeEntry(D, i, b->col, -b->value);
            moveNext(rowB);
        }
    }
    return D;

}

Matrix product(Matrix A, Matrix B){
    if(A == NULL || B == NULL){
        fprintf(stderr, "Matrix Error: product(): NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    if( A->n != B->n){
        fprintf(stderr, "Matrix Error: product(): Matrix dimensions do not match\n");
        exit(EXIT_FAILURE);
    }

    Matrix P = newMatrix(A->n);
    Matrix BT = transpose(B);
    for(int i = 1; i <= A->n; i++){
        if( length(A->row[i]) == 0) continue; //skip zero row
        for(int j = 1; j<= BT->n; j++){
            if( length(BT->row[j]) == 0) continue;

            double dotprod = vectorDot(A->row[i], BT->row[j]);
            if( dotprod != 0.0){
                changeEntry(P, i, j, dotprod);
            }
        }
    }
    freeMatrix(&BT);
    return P;
}

void printMatrix(FILE* out, Matrix M){
    if( M == NULL){
        fprintf(stderr, "Matrix Error: printMatrix(): NULL Matrix reference\n");
        exit(EXIT_FAILURE);
    }
    for(int i = 1; i <= M->n; i++){
        if( length(M->row[i]) == 0) continue;

        fprintf(out, "%d: ", i); //row number
        moveFront(M->row[i]);
        
        while(position(M->row[i]) >= 0){
            Entry E = (Entry)get(M->row[i]); 
            fprintf(out, "(%d, %.1f) ", E->col, E->value);
            moveNext(M->row[i]);
        }
        fprintf(out, "\n");
    }

}
