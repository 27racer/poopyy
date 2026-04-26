#ifndef MOVEMENT_H
#define MOVEMENT_H

enum class Movement {
    Forward,
    Backward,
    Jump,
    Idle
};

int accel_x();
int accel_y();

// limit caps the speed magnitude; m selects the direction of acceleration
int velocity_x(int cvel_x, Movement m, int limit);
int velocity_y(int cvel_y, Movement m, int limit);

#endif 