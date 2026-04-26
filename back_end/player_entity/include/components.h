//all the components are here
//these components are used to construct the entities 
#ifndef COMPONENTS_H_INCLUDED
#define COMPONENTS_H_INCLUDED

#include <cstdint>

inline constexpr float GRAVITY = 10.0f; // pixels/frame², was uint32_t=1 which truncated to 0 in accel_y()
inline constexpr uint32_t MAX_PLAYER_ENTITIES = 1000; // number of player-like entities
inline constexpr uint32_t CHAR_LIMIT = 32;
inline constexpr uint32_t ACCEL = 1;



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

struct Bounding {
    int size_x;
    int size_y;
    bool is_collide;
};
struct Weapon {
    char name[CHAR_LIMIT];
    int dmg;
};
enum class Perks {
  Speed,
  Regen,  
};


#endif