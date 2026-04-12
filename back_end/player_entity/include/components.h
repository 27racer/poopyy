#ifndef COMPONENTS_H_INCLUDED
#define COMPONENTS_H_INCLUDED

static constexpr uint32_t GRAVITY = 1; //not sure about this yet
static constexpr uint32_t MAX_PLAYER_ENTITIES = 1000; //number of player-like entities
static constexpr uint32_t CHAR_LIMIT = 32;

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
//enum class Perks not sure yet
//not sure yetEntity create_entity() {}
//keep track of component users


#endif