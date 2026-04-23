#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "components.h"
#include "player_entity_creator.h"


std::string line;
std::ifstream file;
std::vector<std::vector<std::string>> entities;

ifstream file("placeholder.txt");

void read_entity_file(file){
    if(!file.is_open()){
        std::cerr << "Error: could not open file" << std::endl;
        return;
    }
    
    while(std::getline(file,line)){
        std::vector<std::string> entity_instance;
        while (line >> x){
            entity_instance.push_back(x);

        }
        entities.push_back(entity_instance);
    }
    file.close();
}

update

void write_entity_file(file){
    while 

}