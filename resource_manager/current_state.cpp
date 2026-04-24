#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include "components.h"
#include "player_entity_creator.h"


std::string line;
std::ifstream file;
std::vector<std::vector<std::string>> entities;

std::ifstream file("placeholder.txt");
std::ofstream file("");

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

//create the entity
void update_components(file){
    for(int i = 0; i < entities.size(); i++){
        for(int j = 0; j < entities[i].size(); j++){
            if (entities[i][0]) create_entity();
        }
    }
}

void save_file() {
    std::ofstream saveFile("save.txt");
    if (saveFile.is_open()) {
        //write some things here 
    }
}

//void read_save(filename.txt)