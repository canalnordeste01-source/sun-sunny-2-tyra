#pragma once

#define MAX_TRAFFIC_CARS 8

struct TrafficCar {
    int model_id;
    int color_id;
    float x, y, z;
    float speed;
    bool active;
};

extern TrafficCar g_traffic[MAX_TRAFFIC_CARS];

void traffic_init(float player_z);
void traffic_update(float player_z);
void traffic_draw();

