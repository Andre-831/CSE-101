//-----------------------------------------------------------------------------
// DictionaryClient.c
// Test client for the Dictionary ADT
//-----------------------------------------------------------------------------

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "Dictionary.h"

#define MAX_LEN 180

int main(int argc, char* argv[]){

   Dictionary A = newDictionary();
   int i;
   int  value[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 
                   19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29};
   char* word[] = {"one","two","three","four","five","six","seven","eight",
                   "nine","ten","eleven","twelve","thirteen","fourteen",
                   "fifteen","sixteen","seventeen","eighteen","nineteen",
                   "twenty","twenty-one","twenty-two","twenty-three","twenty-four",
                   "twenty-five","twenty-six","twenty-seven","twenty-eight",
                   "twenty-nine"};


   for(i=0; i<10; i++){
      setValue(A, word[i], value[i]);
   }

   printf("\n");
   printf("***print diagnostic*************************\n");
   printDiagnostic(stdout, A);
   printf("********************************************\n");

   for(i=3; i<10; i++){
      removeKey(A, word[i]);
   }

   printf("\n");
   printf("***print diagnostic*************************\n");
   printDiagnostic(stdout, A);
   printf("********************************************\n");

   for(i=10; i<15; i++){
      setValue(A, word[i], value[i]);
   }

   printf("\n");
   printf("***print diagnostic*************************\n");
   printDiagnostic(stdout, A);
   printf("********************************************\n");

   for(i=15; i<29; i++){
      setValue(A, word[i], value[i]);
   }

   printf("\n");
   printf("***print diagnostic*************************\n");
   printDiagnostic(stdout, A);
   printf("********************************************\n");

   printf("\n");
   printf("***print dictionary*************************\n");
   printDictionary(stdout, A);
   printf("********************************************\n");
   printf("\n");


      //more tests
    fprintf(stdout, "***more tests******************************\n");

    Dictionary B = copy(A);
    printf("copy of dictionary A into dictionary B: \n");
    printDictionary(stdout, B);
    printf("\n");

    printf("A equals B: %s\n", equals(A, B) ? "true" : "false");
    printf("\n");   

       // change B and test equals again
    setValue(B, "twenty", 9999);
    printf("After changing B: \n");
    printf("A equals B? %s\n", equals(A,B) ? "true" : "false");
    printf("\n");

   // test sizes
    printf("size of A: %d\n", size(A));
    printf("size of B: %d\n", size(B));
    printf("\n");

    //test clear
    clear(B);
    printf("After clearing B: \n");
    printf("size of B: %d\n", size(B));

    // contains tests
    printf("contains(A, \"one\"): %s\n", contains(A, "one") ? "true" : "false");
    printf("contains(A, \"banana\"): %s\n", contains(A, "banana") ? "true" : "false");
    printf("\n");


    if(contains(A, "three")){
        printf("getValue(A, \"three\"): %d\n", getValue(A, "three"));
    }
    else{
        printf("A does not contain key \"three\"\n");
    }

    int oldSize = size(A);
    setValue(A, "three", 333);
    printf("After changing value of key \"three\": \n");
    printf("After overwriting A[\"three\"] = 333\n");
    printf("getValue(A, \"three\") = %d (expected 333)\n", getValue(A, "three"));
    printf("size(A) before=%d after=%d \n", oldSize, size(A));
    printf("\n");


    

   freeDictionary(&A);
   freeDictionary(&B);

   return(EXIT_SUCCESS);
}

