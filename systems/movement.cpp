#include "movement.h"
#include "components.h"
#include <algorithm>
#include <cmath>

float accel_x() {
    return ACCEL;
}

float velocity_x(float cvel_x, Movement m, float limit) {
    switch (m) {
        case Movement::Right:
            return std::max(-limit, std::min(limit, cvel_x + accel_x()));
        case Movement::Left:
            return std::max(-limit, std::min(limit, cvel_x - accel_x()));
        case Movement::Dash:
            return (cvel_x >= 0.0f) ? limit * 3.0f : -(limit * 3.0f);
        case Movement::Jump:
            return cvel_x;
        case Movement::Idle:
            return 0.0f;
    }
    return cvel_x;
}

//idk how the jump should work here but i want it to work somewhat like in the dinosaur game where theres an initial impulse
//then there is a bit more acceleration after this
//should i static cast here because GRAVITY was declared as uint32_t??
float accel_y() {
    return GRAVITY * 0.005f;
}

//imo we should have pointers to variables that are used everywhere
float velocity_y(float cvel_y, Movement m, float limit) {
    //basically updated at each cpu clock
    switch (m) {
        case Movement::Jump:
            // initial upward impulse (negative = up in terminal coords); only from ground
            if (cvel_y >= 0.0f) return -limit;
            // already airborne: gravity still applies
            return (cvel_y < limit) ? cvel_y + accel_y() : cvel_y;

        case Movement::Left:
        case Movement::Right:
        case Movement::Dash:
        case Movement::Idle:
            // gravity always pulls down
            return (cvel_y < limit) ? cvel_y + accel_y() : cvel_y;
    }
    return cvel_y;
}
