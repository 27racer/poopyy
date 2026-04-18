#ifndef COMPONENTS_H_INCLUDED
#define COMPONENTS_H_INCLUDED

#include <cstdint>

inline constexpr uint32_t GRAVITY = 1; // not sure about this yet
inline constexpr uint32_t MAX_PLAYER_ENTITIES = 1000; // number of player-like entities
inline constexpr uint32_t CHAR_LIMIT = 32;

uint32_t get_gravity();
uint32_t get_max_player_entities();
uint32_t get_char_limit();

struct Position {
    int x;
    int y;
};

struct Velocity {
    int dx;
    int dy;
};

struct Health {
    int hp;
    //Perks powerup;
};
struct Entity {
    uint32_t id;
};
struct Bounding {
    int size_x;
    int size_y;
    bool is_collide;
};
struct Weapon {
    char name[CHAR_LIMIT];
    int dmg;
};
// enum class Perks not sure yet
// Entity create_entity() {}
// keep track of component users

#endif