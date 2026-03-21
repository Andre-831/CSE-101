#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include <iomanip>
#include "List.h"
/*
List.c
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA6
*/

void shuffle(List& D){

    if (D.length() <= 1){
        return;
    }

    int mid = D.length() / 2;

    List left;
    List right;

    D.moveFront();
    for(int i = 0; i < mid; i++){ //left half 
        left.insertBefore(D.moveNext());
    }

    for(int i = mid; i < D.length(); i++){ //right half
        right.moveBack();
        right.insertBefore(D.moveNext());
    }

    D.clear();
    left.moveFront();
    right.moveFront();

    while(left.position() < left.length() && right.position() < right.length()){
        D.insertBefore(right.moveNext());
        D.insertBefore(left.moveNext());
    }
    while(left.position() < left.length()){
        D.insertBefore(left.moveNext());
    }
    while(right.position() < right.length()){
        D.insertBefore(right.moveNext());
    }

    D.moveFront();
    



}



int main(int argc, char* argv[]){

    if (argc != 2){
        std::cerr << "Usage: " << argv[0] << " <DeckSize>" << std::endl;
        return EXIT_FAILURE;
    }

    int deckSize = std::atoi(argv[1]);

    if (deckSize < 1){
        std::cerr << " Error: DeckSize must be a positive integer" << std::endl;
        return EXIT_FAILURE;
    }

    std::cout << "deck size       shuffle count\n";

    std::cout << "------------------------------" << std::endl;
    

    for(int i = 1; i <= deckSize; i++){
        List deck;
        for(int j = 0; j < i; j++){
            deck.insertBefore(j);
        }
        List original = deck;
        
        int count = 0;

        shuffle(deck);
        count++;
        while(!(deck == original)){
            shuffle(deck);
            count++;
        }
        std::cout << std::left;
        std::cout << " " << std::setw(16) << i << count << "\n";     
    }   

    return EXIT_SUCCESS;
}