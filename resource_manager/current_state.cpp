#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "components.h"
#include "player_entity_creator.h"


std::vector<std::vector<std::string>> entities;

void read_entity_file(const std::string& path){
    std::ifstream file(path);
    if(!file.is_open()){
        std::cerr << "Error: could not open file" << std::endl;
        return;
    }

    std::string line;
    while(std::getline(file, line)){
        std::istringstream iss(line);
        std::vector<std::string> entity_instance;
        std::string tok;
        while (iss >> tok){
            entity_instance.push_back(tok);
        }
        if (!entity_instance.empty()) entities.push_back(std::move(entity_instance));
    }
}

//create the entity
void update_components(){
    for(std::size_t i = 0; i < entities.size(); i++){
        if (!entities[i].empty()) create_entity();
    }
}

void save_file() {
    std::ofstream saveFile("save.txt");
    if (saveFile.is_open()) {
        //write some things here
    }
}

//void read_save(filename.txt)
