#ifndef CURRENT_STATE_H
#define CURRENT_STATE_H

#include <string>
#include <vector>

extern std::vector<std::vector<std::string>> entities;

void read_entity_file(const std::string& path);
void update_components();
void save_file();

#endif // CURRENT_STATE_H
