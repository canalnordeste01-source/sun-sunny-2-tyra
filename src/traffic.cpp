#include "traffic.h"
#include <stdlib.h>

TrafficCar g_traffic[MAX_TRAFFIC_CARS];

void traffic_init(float player_z) {
    for (int i = 0; i < MAX_TRAFFIC_CARS; i++) {
        g_traffic[i].model_id = i % 3;
        g_traffic[i].color_id = (i * 37) % 16;
        g_traffic[i].x = (i % 2 == 0) ? -4.5f : 4.5f;
        g_traffic[i].y = 0.0f;
        g_traffic[i].z = player_z + 30.0f + (i * 35.0f);
        g_traffic[i].speed = 0.55f + (i % 3) * 0.12f;
        g_traffic[i].active = true;
    }
}

void traffic_update(float player_z) {
    for (int i = 0; i < MAX_TRAFFIC_CARS; i++) {
        if (!g_traffic[i].active) continue;

        g_traffic[i].z += g_traffic[i].speed;

        // Limite duro de 8 carros reciclados para preservar RAM/VRAM do PS2
        if (g_traffic[i].z < player_z - 90.0f) {
            g_traffic[i].z = player_z + 190.0f + (rand() % 60);
            g_traffic[i].model_id = rand() % 3;
            g_traffic[i].color_id = rand() % 16;
        }
    }
}

void traffic_draw() {
    // Renderizacao 3D dos 8 carros via Tyra Engine entra aqui
}

