
/*
Words.cpp
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA8
*/
#include<iostream>
#include<stdexcept>
#include<sstream>
#include<fstream>
#include<string>
#include <cstdlib>
#include"Dictionary.h"


int main(int argc, char** argv){

    std::string delim = " \t\n\r\\\"\',<.>/?;:[{]}|`~!@#$%^&*()-_=+0123456789";


    if(argc != 3){
        std::cout << "Usage: Words <input file> <output file>" << std::endl;
        return EXIT_FAILURE;
    }

    std::ifstream in(argv[1]);
    std::ofstream out(argv[2]);

    if(!in.is_open()){
        std::cout << "Unable to open file " << argv[1] << "for reading" << std::endl;
        return EXIT_FAILURE;
    }
    if(!out.is_open()){
        std::cout << "Unable to open file " << argv[2] << "for writing" << std::endl;
        return EXIT_FAILURE;
    }

    Dictionary D;

    int index = 0;

    std::string line;

    while(std::getline(in, line)){
        std::string token = "";

        for(char c : line){
            if(delim.find(c) != std::string::npos){ //if c is in delim
                if(token != ""){
                    if(!D.contains(token)){
                        D.setValue(token, index);
                        index++;
                    }
                    token.clear();
                }
            }
            else{
                token.push_back(c);
            }
        }
        if(token != ""){
            if(!D.contains(token)){
                D.setValue(token, index);
                index++;
            }
        }

    }
    out << "(";
    D.begin();
    if(D.hasCurrent()){
        out << D.currentVal();
        D.next();
    }
    while(D.hasCurrent()){
        out << ", " << D.currentVal();
        D.next();
    }
    out << ")" << std::endl;

    out << std::endl; 


    //output words in sorted order 
    for(D.begin(); D.hasCurrent(); D.next()){
        out << D.currentKey() << std::endl;
    }
    


    return EXIT_SUCCESS;
}