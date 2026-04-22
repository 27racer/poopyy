#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "components.h"
#include "player_entity_creator.h"


std::string line;
std::ifstream file;
std::string[MAX_PLAYER_ENTITIES] entities;

ifstream file("placeholder.txt");

void read_entity_file(file){
    if(!file.is_open()){
        std::cerr << "Error: could not open file" << std::endl;
        return;
    }
    std::vector<std::string> entity_instance;
    while(std::getline(file,line)){
        std::string x;
        line >> x;
        entity_instance.push_back(x);
    }
}

void write_entity_file(file){
    while 

}