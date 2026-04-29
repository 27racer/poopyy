//all the components are here
//these components are used to construct the entities 
#ifndef COMPONENTS_H_INCLUDED
#define COMPONENTS_H_INCLUDED

#include <cstdint>

inline constexpr float    GRAVITY            = 10.0f;
inline constexpr uint32_t MAX_PLAYER_ENTITIES = 1000;
inline constexpr uint32_t CHAR_LIMIT          = 32;
inline constexpr float    ACCEL               = 0.08f;



struct Position {
    float x;
    float y;
};

struct Velocity {
    float dx;
    float dy;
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

struct Collider {
    int x, y;  // top-left corner (game units)
    int w, h;  // dimensions (game units)
};

enum class Perks {
  Dash,
  Regen,  
};


#endif