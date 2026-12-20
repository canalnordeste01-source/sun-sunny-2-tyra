#include "bike.h"
#include "player.h"

Bike g_bike;

void bike_init_at(float x, float y, float z) {
    g_bike.x = x;
    g_bike.y = y;
    g_bike.z = z;
    g_bike.yaw = 0.0f;
    g_bike.speed = 0.0f;
    g_bike.spawned = true;
}

void bike_update(float steer_input, bool pedal_pressed, bool hop_pressed) {
    (void)hop_pressed;

    g_bike.yaw += steer_input * 0.06f;

    if (pedal_pressed) {
        g_bike.speed += 0.08f;
        if (g_bike.speed > 1.35f) g_bike.speed = 1.35f;
    } else {
        g_bike.speed *= 0.96f;
        if (g_bike.speed < 0.01f) g_bike.speed = 0.0f;
    }

    g_bike.x += steer_input * g_bike.speed * 0.25f;
    g_bike.z += g_bike.speed;

    if (g_player.on_bike) {
        g_player.x = g_bike.x;
        g_player.y = g_bike.y;
        g_player.z = g_bike.z;
    }
}

