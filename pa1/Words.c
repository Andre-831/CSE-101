/*
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA1
*/

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <stdbool.h>
#include <string.h>
#include "List.h"

//true if word oin buffer 
// Returns true if char array buf contains word, false otherwise. Array buf 
// must consist of consecutive strings separated by the null '\0' character.
bool find(char* word, char* buf, int n){
   char* next = buf;
   int i;
   for( i=0; i<n; i++ ){
      if( strcmp(word, next)==0 ){
         return true;
      }
      next += (strlen(next)+1);
   }
   return false;
}

int main(int argc, char* argv[]){
    const size_t lineBufferSize = 5000;
    const size_t tokenBufferSizeIncrement = 1000;
    char lineBuffer[lineBufferSize];
    char* token;                       // a single token in lineBuffer
    char* tokenBuffer;                 // concatenation of all tokens, separated by \0
    size_t tokenBufferSize;            // current physical size of tokenBuffer
    int tokenBufferNext;               // index of next open element in tokenBuffer
    int tokenCount;
    int i;
    char delim[] = " \t\n\r\\\"\',<.>/?;:[{]}|`~!@#$%^&*()-_=+0123456789";
    
    if (argc != 3){
        fprintf(stderr, "Usage: %s <input file> <output file>\n", argv[0]);
        exit(EXIT_FAILURE);
    }
    FILE* infile = fopen(argv[1], "r");
    FILE* outfile = fopen(argv[2], "w");

   if( infile==NULL ){
      fprintf(stderr, "Unable to open file %s for reading\n", argv[1]);
      exit(EXIT_FAILURE);
   }
   if( outfile==NULL ){
      fprintf(stderr, "Unable to open file %s for writing\n", argv[2]);
      exit(EXIT_FAILURE);
   }
    
    tokenCount = 0;
    tokenBufferSize = tokenBufferSizeIncrement;
    tokenBuffer = calloc(tokenBufferSize, sizeof(char));
    tokenBufferNext = 0;
    //read words
    while(fgets(lineBuffer, lineBufferSize, infile) != NULL){
        token = strtok(lineBuffer, delim);
        while(token != NULL){
            if(!find(token, tokenBuffer, tokenCount)){
                //grow buffer if needed
                if( strlen(token)+2 > tokenBufferSize-tokenBufferNext ){
                    tokenBufferSize += tokenBufferSizeIncrement;
                    tokenBuffer = realloc(tokenBuffer, tokenBufferSize*sizeof(char));
                }
                //copy word to buffer
                strcpy(tokenBuffer+tokenBufferNext, token);
                tokenBufferNext += (strlen(token)+1);
                tokenCount++;
            }
            token = strtok(NULL, delim);
        }
    }

    List L = newList();

    char* words[tokenCount]; // array of pointers to words in tokenBuffer
    char* p = tokenBuffer;

    for( int i = 0; i < tokenCount; i++){
        words[i] = p; // point to beginning of each word
        p += (strlen(p)+1); 
    }

    for(  i = 0; i < tokenCount; i++){
        if( length(L) == 0){
            append(L, i);
        }
        else{
            moveFront(L); //start at front

            // move forward while new word comes after the current word
            while( position(L) >= 0 && strcmp(words[i], words[get(L)]) > 0 ){
                moveNext(L);
            }
            if(position(L) == -1) append(L, i); // insert at end if we reach back
            else insertBefore(L, i); 

    }
}

//output

printList(outfile, L); //print list of indices
fprintf(outfile, "\n"); 


moveFront(L); // use list of indices to print words in order
while( position(L) >= 0){
    fprintf(outfile, "%s\n", words[get(L)]);
    moveNext(L);
}


//clean
free(tokenBuffer);
freeList(&L);
fclose(infile);
fclose(outfile);
return EXIT_SUCCESS;

}