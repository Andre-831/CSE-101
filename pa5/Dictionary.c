/*
Dictionary.c
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA5
*/
#include "Dictionary.h"
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>
#include <assert.h>
#include <stdint.h>
#include <math.h>


// Constants for table array (sparse, indices to data array)
const size_t TableInitialSize = 8;
const double TableLoadFactorThreshold = 0.67;
const int TableExpandFactor1 = 4;
const int TableExpandFactor2 = 2;
const int TableSizeThreshold = 50000;
const int TableEmpty = 0;
const int TableDeleted = -1;

// Constants for data array (dense, dictionary data)
const size_t DataInitialSize = 1;
const double DataExpandFactor = 1.5;
const double DataDensityThreshold = 0.8;
const keyType DataEmpty = NULL;
const char dummy[] = {255, 0}; // array is const
const keyType DataDeleted = dummy; // pointer is const


typedef uint64_t codeType; 

typedef struct element{
    keyType key; //points to stored key
    valType value; 
    codeType code; // hash code of key
} element;

struct DictionaryObj{
    int64_t* table;
    size_t tableSize;
    double tableLoadFactor;

    double dataDensity;

    element* data;
    uint64_t dataSize;
    uint64_t numPairs;
    uint64_t numDeleted;    
    uint64_t nextIndex;
    
};

// Required Helper functions ---------------------------------------------------
// hash()
// Returns the hash code for key k.
codeType hash(keyType k) {
 codeType magicNumber1 = 0xcbf29ce484222325;
 codeType magicNumber2 = 0x100000001b3;
 codeType result = magicNumber1;
 codeType nextChar = *k; // get 1st char in k
 while( nextChar ) { // while not at end of k
 result ^= nextChar; // result = result (exor) nextChar
 result *= magicNumber2; // result = result * magicNumber2
 nextChar = *(++k); // get next char
 }
 return result;
}



uint64_t findSlot(Dictionary D, keyType k, codeType code);
void insertIndex(int64_t* T, size_t m, size_t idx, codeType code);
void expandTable(Dictionary D);
void expandData(Dictionary D);
void compactData(Dictionary D);

// probe()
// Returns the ith term in the probe sequence for code.
size_t probe(codeType code, size_t tbl_size, size_t i){
 codeType h1 = code & (tbl_size-1); // code % tbl_size
 codeType h2 = 2*(code & (tbl_size/2 - 1)) + 1; // 2*(code % tbl_size/2) + 1
 return (h1 + i*h2) & (tbl_size-1); // (h1 + i*h2) % tbl_size
}


// Optional Helper functions ---------------------------------------------------
// findSlot()
// Steps through the probe sequence for code=hash(k). If the Dictionary contains
// key k, returns the slot in D->table containing the index of key k in D->data.
// Otherwise, returns the first slot in D->table that contains either the special
// value TableEmpty or the special value TableDeleted.
uint64_t findSlot(Dictionary D, keyType k, codeType code){
    uint64_t firstDeleted = UINT64_MAX;
    for(size_t i =0; i < D->tableSize; i++){
        size_t slot = probe(code, D->tableSize, i);
        int64_t t = D->table[slot]; 

        if( t == TableEmpty){
         return (firstDeleted != UINT64_MAX) ? firstDeleted : slot; //return first deleted slot if found, otherwise return empty slot
        }
        if( t == TableDeleted){
            if(firstDeleted == UINT64_MAX){
                firstDeleted = (uint64_t)slot; //record first deleted slot
            }
            continue;
        }

        uint64_t index = (uint64_t)t;
        keyType dk = D->data[index].key; //dk => dictionary key, slot contains index to data
        if( dk != DataEmpty && dk != DataDeleted){
            if(D->data[index].code == code && strcmp(k, dk) == 0){
                return (uint64_t)slot;
            }
        }

    }
    return (firstDeleted != UINT64_MAX) ? firstDeleted : 0;
}


// insertIndex()
// Steps through the probe sequence for code and inserts idx into the first
// slot in array T (of length m) at which either the special value TableEmpty
// or the special value TableDeleted are found.
void insertIndex(int64_t* T, size_t m, size_t idx, codeType code){
    for(size_t i = 0; i < m; i++){
        size_t slot = probe(code, m, i);
        if( T[slot] == TableEmpty || T[slot] == TableDeleted){
            T[slot] = (int64_t)idx;
            return;
        }
    }
}


// expandTable()
// Expands length of array D->table. If tableSize<TableSizeThreshold, increases
// size by TableExpandFactor1, otherwise increases size by TableExpandFactor2.
// Re-inserts indices of D->data into D->table.
void expandTable(Dictionary D){
    if(D->dataDensity < DataDensityThreshold){
        compactData(D);

    }
    size_t factor = (D->tableSize < (size_t)TableSizeThreshold) ? TableExpandFactor1 : TableExpandFactor2;

    size_t newSize = D->tableSize * factor;
    int64_t* newTable = calloc(newSize, sizeof(int64_t));
    assert(newTable != NULL);

    //reinsert indices into new table
    for(uint64_t i = 0; i < D->dataSize; i++){
        keyType k = D->data[i].key;
        if( k != DataEmpty && k != DataDeleted){
            codeType code = D->data[i].code;
            insertIndex(newTable, newSize, i, code);
        }
    }
    free(D->table);
    D->table = newTable;
    D->tableSize = newSize;
    D->tableLoadFactor = (double)D->numPairs / D->tableSize;

}

// expandData()
// Expands length of array D->data, leaving contents unchanged.
void expandData(Dictionary D){
    uint64_t oldSize = D->dataSize;
    uint64_t newSize = (uint64_t)oldSize + (oldSize + 1)/2; //round up 

    if( newSize <= oldSize){
        newSize = oldSize + 1; //ensure data size increases
    }

    element* newData = realloc(D->data, newSize * sizeof(element));
    assert(newData != NULL);
    D->data = newData;

    for(uint64_t i = oldSize; i < newSize; i++){
        D->data[i].key = DataEmpty;
        D->data[i].value = 0;
        D->data[i].code = 0;
    }
    D->dataSize = newSize;
}


// compactData()
// Removes the deleted elements from array D->data, making its entries contiguious,
// and sets D->dataDensity equal to 1.
void compactData(Dictionary D){
    uint64_t newIndex = 1;

    for(uint64_t i = 1; i < D->dataSize; i++){
        keyType k = D->data[i].key;
        if(k == DataEmpty){
            break;
        }
        if(k != DataDeleted){
            if( newIndex != i){
                D->data[newIndex] = D->data[i];
            }
            newIndex++;
        }

    }
    for(uint64_t i = newIndex; i < D->dataSize; i++){
        D->data[i].key = DataEmpty;
        D->data[i].value = 0;
        D->data[i].code = 0;
    }
    D->dataDensity = 1.0;
    D->numDeleted = 0;
    D->nextIndex = newIndex;
}



// Constructors-Destructors ---------------------------------------------------


// newDictionary()
// Constructs a new empty Dictionary.
Dictionary newDictionary(void){
    Dictionary D = malloc(sizeof(struct DictionaryObj));
    assert(D != NULL);

    D->tableSize = TableInitialSize;
    D->table = calloc(D->tableSize, sizeof(int64_t));
    assert(D->table != NULL);
    D->tableLoadFactor = 0.0;


    D->dataSize = DataInitialSize;
    D->data = calloc(D->dataSize, sizeof(element));
    assert(D->data != NULL);

    D->data[0].key = DataEmpty;
    D->data[0].value = 0;

    D->numPairs = 0;
    D->numDeleted = 0;
    D->nextIndex = 1;
    D->dataDensity = 1.0;

    return D;
}


// freeDictionary()
// Frees heap memory associated with *pD, and sets *pD to NULL.
void freeDictionary(Dictionary* pD){

    assert(pD != NULL);
    assert(*pD != NULL);

    Dictionary D = *pD;

    for(uint64_t i = 0; i < D->dataSize; i++){
        keyType k = D->data[i].key;
        if( k != DataEmpty && k != DataDeleted){
            free((char*)k);
        }
    }
    free(D->table);
    free(D->data);
    free(D);
    *pD = NULL;
}


// size()
// Returns the number of key-value pairs in D.
int size(Dictionary D){
    if( D == NULL){
        fprintf(stderr, "Dictionary Error: size(): NULL Dictionary reference\n");
        exit(EXIT_FAILURE);
    }
    return D->numPairs;
}


// contains()
// Returns true if D contains a pair with key k, returns false otherwise.
bool contains(Dictionary D, keyType k){
    if( D == NULL){
        fprintf(stderr, "Dictionary Error: contains(): NULL Dictionary reference\n");
        exit(EXIT_FAILURE);
    }
    if( k == NULL){
        fprintf(stderr, "Dictionary Error: contains(): NULL key reference\n");
        exit(EXIT_FAILURE);
    }
    codeType code = hash(k);
    uint64_t slot = findSlot(D, k, code);

    int64_t t = D->table[slot];
    if( t == TableEmpty || t == TableDeleted) return false;

    uint64_t index = (uint64_t)t;

    keyType dk = D->data[index].key; //dk => dictionary key
    if ( dk != DataEmpty && dk != DataDeleted && strcmp(k, dk) == 0){
        return true;
    }
    return false;
}

// getValue()
// Returns the value associated with key k.
// pre: contains(D, k)
valType getValue(Dictionary D, keyType k){
    if( D == NULL){
        fprintf(stderr, "Dictionary Error: getValue(): NULL Dictionary reference\n");
        exit(EXIT_FAILURE);
    }
    if( k == NULL){
        fprintf(stderr, "Dictionary Error: getValue(): NULL key reference\n");
        exit(EXIT_FAILURE);
    }
    assert(contains(D, k));

    codeType code = hash(k);

    uint64_t slot = findSlot(D, k, code);
    uint64_t index = (uint64_t)D->table[slot];

    return D->data[index].value;
}

// Manipulation procedures ----------------------------------------------------


// clear()
// Sets D to the empty state.
void clear(Dictionary D){
    if( D == NULL){
        fprintf(stderr, "Dictionary Error: clear(): NULL Dictionary reference\n");
        exit(EXIT_FAILURE);
    }
    for(uint64_t i = 0; i < D->dataSize; i++){
        keyType k = D->data[i].key;
        if( k != DataEmpty && k != DataDeleted){
            free((char*)k);
        }
    }

    //set all table entries to empty
    for(size_t i = 0; i < D->tableSize;i++){
        D->table[i] = TableEmpty;
    }


    for(uint64_t i = 0; i < D->dataSize; i++){ //set data array to empty
        D->data[i].key = DataEmpty;
        D->data[i].value = 0;
        D->data[i].code = 0;
    }

    D->numPairs = 0;
    D->numDeleted = 0;
    D->nextIndex = 1;
    D->tableLoadFactor = 0.0;
    D->dataDensity = 1.0;
    
}

// setValue()
// If D contains a pair with key==k, overwrites the associated value with v,
// otherwise inserts the new pair (k, v) into D.
void setValue(Dictionary D, keyType k, valType v){

    if( D == NULL ){
        fprintf(stderr, "Dictionary Error: setValue(): NULL Dictionary reference\n");
        exit(EXIT_FAILURE);
    }
    if( k == NULL){
        fprintf(stderr, "Dictionary Error: setValue(): NULL key reference\n");
        exit(EXIT_FAILURE);
    }
    codeType code = hash(k);

    uint64_t slot = findSlot(D, k, code);
    int64_t t = D->table[slot];

    if(t != TableEmpty && t != TableDeleted){ //key already exists, overwrite value
        uint64_t index = (uint64_t)t;
        D->data[index].value = v;
        return;
    }

    //key does not exist, insert new pair

    if(D->nextIndex >= D->dataSize){ //check if data array needs to be expanded
        expandData(D);
    }

    char* keyCopy = malloc(strlen(k)+1);
    assert(keyCopy != NULL);
    strcpy(keyCopy, k);



    uint64_t index = D->nextIndex;
    D->data[index].key = keyCopy;
    D->data[index].value = v;
    D->data[index].code = code; // insert at nextIndex for insertion order



    D->table[slot] = (int64_t)index;
    D->numPairs++;
    D->nextIndex++;

    D->tableLoadFactor = (double)D->numPairs / D->tableSize;

    if( D->tableLoadFactor > TableLoadFactorThreshold){
        expandTable(D);
    }

    if(D->numPairs + D->numDeleted == 0) {
        D->dataDensity = 1.0;
    }
    else{
        D->dataDensity = (double)D->numPairs / (D->numPairs + D->numDeleted);
    }
}


// removeKey()
// Deletes the pair with key==k from D.
// pre: contains(D, k)
void removeKey(Dictionary D, keyType k){
    if( D == NULL){
        fprintf(stderr, "Dictionary Error: removeKey(): NULL Dictionary reference\n");
        exit(EXIT_FAILURE);
    }
    if( k == NULL){
        fprintf(stderr, "Dictionary Error: removeKey(): NULL key reference\n");
        exit(EXIT_FAILURE);
    }
    assert(contains(D, k));

    codeType code = hash(k);
    uint64_t slot = findSlot(D, k, code);
    uint64_t index = (uint64_t)D->table[slot];

    D->table[slot] = TableDeleted; // mark slot as deleted

    keyType old = D->data[index].key;
    if( old != DataEmpty && old != DataDeleted){
        free((char*)old);
    }
    D->data[index].key = DataDeleted; // mark data entry as deleted

    D->numPairs--;
    D->numDeleted++;

    //update info
    D->tableLoadFactor = (double)D->numPairs / D->tableSize;
    if(D->numPairs + D->numDeleted == 0){
        D->dataDensity = 1.0;
    }
    else{
        D->dataDensity = (double)D->numPairs / (D->numPairs + D->numDeleted);
    }
}

// Other operations -----------------------------------------------------------


// copy()
// Returns a new Dictionary containing the same key-value pairs as D.
Dictionary copy(Dictionary D){
    if(D == NULL){
        fprintf(stderr, "Dictionary Error: copy(): NULL Dictionary reference\n");
        exit(EXIT_FAILURE);
    }
    Dictionary C = newDictionary();

    for(uint64_t i =1; i < D->nextIndex; i++){
        keyType k = D->data[i].key;
        if( k != DataEmpty && k != DataDeleted){
            valType v = D->data[i].value;
            setValue(C, k, v);
        }
    }
    return C;
}


bool equals(Dictionary A, Dictionary B){
    if( A == NULL || B == NULL){
        fprintf(stderr, "Dictionary Error: equals(): NULL Dictionary reference\n");
        exit(EXIT_FAILURE);
    }
    if( A->numPairs != B->numPairs) return false;

    for(uint64_t i =1; i < A->nextIndex; i++){
        keyType k = A->data[i].key;

        if( k == DataDeleted || k == DataEmpty) continue;

        if( !contains(B, k) || getValue(B, k) != A->data[i].value){
            return false;
        }
    }
    return true;
}



void printDictionary(FILE* out, Dictionary D){
    if( D == NULL){
        fprintf(stderr, "Dictionary Error: printDictionary(): NULL Dictionary reference\n");
        exit(EXIT_FAILURE);
    }
    for(uint64_t i = 1; i < D->nextIndex; i++){
        keyType k = D->data[i].key;
        if( k != DataEmpty && k != DataDeleted){
            valType v = D->data[i].value;
            fprintf(out, "%s : %d\n", k, v);
        }
    }
}


void printDiagnostic(FILE* out, Dictionary D){
    if( out == NULL){
        fprintf(stderr, "Dictionary Error: printDiagnostic(): NULL FILE reference\n");
        exit(EXIT_FAILURE);
    }
    if( D == NULL){
        fprintf(stderr, "Dictionary Error: printDiagnostic(): NULL Dictionary reference\n");
        exit(EXIT_FAILURE);
    }
    fprintf(out, "\n");
    fprintf(out, "Data: \n");
    
    for(uint64_t i = 0; i < D->dataSize; i++){
        keyType k = D->data[i].key;
        if( k == DataEmpty){
            fprintf(out, "(null) : %d : %" PRIu64 "\n", D->data[i].value, (uint64_t)D->data[i].code);
        }
        else{
            fprintf(out, "%s : %d : %" PRIu64 "\n", k , D->data[i].value, (uint64_t)D->data[i].code);
        }
    }
    fprintf(out, "numPairs: %" PRIu64 "\n", D->numPairs);
    fprintf(out, "numDeleted: %" PRIu64 "\n", D->numDeleted);
    fprintf(out, "dataSize: %" PRIu64 "\n", D->dataSize);
    fprintf(out, "dataNextIndex: %" PRIu64 "\n", D->nextIndex);
    fprintf(out, "dataDensity: %f\n", D->dataDensity);
    fprintf(out, "\n");

    fprintf(out, "Table: \n");
    for(size_t i = 0; i < D->tableSize; i++){
        fprintf(out, "%zu : %" PRId64 "\n", i, D->table[i]);
    }

    double loadFactor = 0.0;

    if(D->tableSize > 0){
        loadFactor = (double)D->numPairs / D->tableSize;
    }
    fprintf(out, "tableSize: %zu\n", D->tableSize);
    fprintf(out, "tableLoadFactor: %f\n", loadFactor);

}

