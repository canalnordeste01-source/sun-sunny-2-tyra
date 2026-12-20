#pragma once

struct Bike {
    float x, y, z;
    float yaw;
    float speed;
    bool spawned;
};

extern Bike g_bike;

void bike_init_at(float x, float y, float z);
void bike_update(float steer_input, bool pedal_pressed, bool hop_pressed);

