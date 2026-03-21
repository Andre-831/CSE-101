/*
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA4
*/
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include "Matrix.h"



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
    
    int n = 0;
    int a = 0, b = 0;

    if( fscanf(in, "%d %d %d", &n, &a, &b ) != 3 ){
        fprintf(stderr, "Invalid input format\n");
        exit(EXIT_FAILURE);

    }

    Matrix A = newMatrix(n);
    Matrix B = newMatrix(n);

    //read entries for A
    for(int i = 0; i < a; i++){

        int x = 0, y = 0;
        double z = 0.0;

        if(fscanf(in, "%d %d %lf", &x, &y, &z) != 3){
            fprintf(stderr, "Invalid input format");
            exit(EXIT_FAILURE);
        }
        changeEntry(A,x,y,z);
    }
    
    for(int i = 0; i < b; i++){ // entries for b
        int x = 0, y= 0;
        double z = 0.0;
        if(fscanf(in, "%d %d %lf", &x, &y, &z) != 3){
            fprintf(stderr, "Invalid input format");
            exit(EXIT_FAILURE);
        }
        changeEntry(B,x,y,z);

    }


    Matrix C;
    Matrix AT;

    fprintf(out, "A has %d non-zero entries:\n", numNonZero(A));
    printMatrix(out,A);
    fprintf(out, "\n");

    fprintf(out, "B has %d non-zero entries:\n", numNonZero(B));
    printMatrix(out,B);
    fprintf(out, "\n");

    fprintf(out, "(1.5)*A =\n");
    C = scalarMult(1.5,A);
    printMatrix(out,C);
    fprintf(out, "\n");
    freeMatrix(&C);

    fprintf(out, "A+B =\n");
    C = sum(A,B);
    printMatrix(out,C);
    fprintf(out, "\n");
    freeMatrix(&C);

    fprintf(out, "A+A =\n");
    C = sum(A,A);
    printMatrix(out,C);
    fprintf(out, "\n");
    freeMatrix(&C);

    fprintf(out, "B-A =\n");
    C = diff(B,A);
    printMatrix(out,C);
    fprintf(out, "\n");
    freeMatrix(&C);

    fprintf(out, "A-A =\n");
    C = diff(A,A);
    printMatrix(out,C);
    fprintf(out, "\n");
    freeMatrix(&C);


    fprintf(out, "Transpose(A) =\n");
    AT = transpose(A);
    printMatrix(out,AT);
    fprintf(out, "\n");
    freeMatrix(&AT);

    fprintf(out, "A*B =\n");
    C = product(A,B);
    printMatrix(out,C);
    fprintf(out, "\n");
    freeMatrix(&C);

    fprintf(out, "B*B =\n");
    C = product(B,B);
    printMatrix(out,C);
    fprintf(out, "\n");
    freeMatrix(&C);

    freeMatrix(&A);
    freeMatrix(&B);

    fclose(in);
    fclose(out);
    
    return EXIT_SUCCESS;

}




