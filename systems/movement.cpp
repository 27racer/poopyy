#include "movement.h"
#include "components.h"
#include <cmath>

int accel_x() {
    return static_cast<int>(ACCEL);
}

int velocity_x(int cvel_x, Movement m, int limit) {
    //basically updated at each cpu clock
    switch (m) {
        case Movement::Forward:
            if (cvel_x < limit) return cvel_x + accel_x();
            else return cvel_x;

        case Movement::Backward:
            if (cvel_x > 0) return cvel_x - accel_x();
            else return cvel_x;

        case Movement::Jump:
        case Movement::Idle:
            return cvel_x;
    }
    return cvel_x;
}

//idk how the jump should work here but i want it to work somewhat like in the dinosaur game where theres an initial impulse
//then there is a bit more acceleration after this
//should i static cast here because GRAVITY was declared as uint32_t??
// Note: GRAVITY * 0.5 previously truncated to 0 (integer × 0.5 = 0). Cast first.
int accel_y() {
    return static_cast<int>(static_cast<float>(GRAVITY) * 0.5f);
}

//imo we should have pointers to variables that are used everywhere
int velocity_y(int cvel_y, Movement m, int limit) {
    //basically updated at each cpu clock
    switch (m) {
        case Movement::Jump:
            if (cvel_y < limit) return cvel_y + accel_y();
            else return cvel_y;

        case Movement::Forward:
        case Movement::Backward:
        case Movement::Idle:
            return cvel_y;
    }
    return cvel_y;
}
