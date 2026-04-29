#ifndef MOVEMENT_H
#define MOVEMENT_H

enum class Movement {
    Left,
    Right,
    Jump,
    Dash,
    Idle
};

float accel_x();
float accel_y();

// limit caps the speed magnitude; m selects the direction of acceleration
float velocity_x(float cvel_x, Movement m, float limit);
float velocity_y(float cvel_y, Movement m, float limit);

#endif
