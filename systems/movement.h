#ifndef MOVEMENT_H
#define MOVEMENT_H

enum class Movement {
    Forward,
    Backward,
    Jump
};

int accel_x();

int velocity_x(cvel_x);

int accel_y();

int velocity_y(cvel_y);

#endif MOVEMENT_H