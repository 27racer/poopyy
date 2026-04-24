#include <cmath>

enum class Movement {
    Forward,
    Backward,
    Jump
};

int accel_x() {
    return ACCEL;
}

int velocity_x(cvel_x) {
    //basically updated at each cpu clock 
    switch (move) {
        case Movement::Forward:
            if (cvel_x < limit) return (cvel_x + accel_x(cvel_x));
            else return cvel_x;

        case Movement::Backward:
            if (cvel_x > 0) return (cvel_x - accel_x(cvel));
            else return cvel_x;

    }
}
//idk how the jump should work here but i want it to work somewhat like in the dinosaur game where theres an initial impulse
//then there is a bit more acceleration after this
//should i static cast here because GRAVITY was declared as uint32_t??
int accel_y() {
    return GRAVITY * 0.5;
}
//imo we should have pointers to variables that are used everywhere 
int velocity_y(cvel_y) {
    //basically updated at each cpu clock 
    switch (move) {
        case Movement::Jump:
            if (cvel_y < limit) return (cvel_y + accel_y(cvel_y));
            else return cvel_x;

       
    }
}

