/*
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA5
*/
#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include <ctype.h>
#include <string.h>
#include "Dictionary.h"




int main(int argc, char* argv[]){

    const size_t lineBufferSize = 5000;
    char delim[] = " \t\n\r\\\"\',<.>/?;:[{]}|`~!@#$%^&*()-_=+0123456789";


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

    char lineBuffer[lineBufferSize];
    char* token;

    Dictionary D = newDictionary();

    while(fgets(lineBuffer, lineBufferSize, in) != NULL){
        token = strtok (lineBuffer, delim);
        while(token != NULL){

            //lowercase tokens
            for(int i = 0; token[i] != '\0'; i++){
             token[i] = tolower(token[i]);
            }
            
            if(contains(D, token)){
                int count = getValue(D, token);
                setValue(D, token, count+1);
            }
            else{
                setValue(D, token, 1);
            }
            token = strtok(NULL, delim);
        }

    }
    fprintf(out, "\n");
    printDictionary(out, D);
    fprintf(out, "\n");
    

    freeDictionary(&D);
    fclose(in);
    fclose(out);

    return EXIT_SUCCESS;
}
