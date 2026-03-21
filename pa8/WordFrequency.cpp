
/*
Words.cpp
Andre Ballesteros 
1996680 anballes@ucsc.edu
PA8
*/
#include<iostream>
#include<stdexcept>
#include<fstream>
#include<string>
#include <cstdlib>
#include <cctype>
#include<sstream>
#include<algorithm>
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
    std::string token;
    size_t begin, end, len;

    std::string line;
    while(std::getline(in, line)){
        len = line.length();

      begin = std::min(line.find_first_not_of(delim, 0), len);
      end   = std::min(line.find_first_of(delim, begin), len);
      token = line.substr(begin, end-begin);

        while(token != ""){
            for(char& c : token){
                c = std::tolower(c);
            }
            if(D.contains(token)){
                D.setValue(token, D.getValue(token)+1);
            }else{
                D.setValue(token, 1);   
            }
            begin = std::min(line.find_first_not_of(delim, end + 1), len);
            end   = std::min(line.find_first_of(delim, begin), len);
            token = line.substr(begin, end-begin);
         }


    }
    out << std::endl;
    out << D;
    out << std::endl;

    in.close();
    out.close();

    return EXIT_SUCCESS;

}