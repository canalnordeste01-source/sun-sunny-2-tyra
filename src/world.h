#pragma once

enum WorldZone {
    ZONE_ALLEY = 0,
    ZONE_SUN_CITY
};

extern WorldZone g_zone;
extern bool g_alley_exit_triggered;

void world_init_alley();
void world_update_alley(float player_x, float player_z, bool on_bike);
void world_enter_sun_city();
void world_update_sun_city(float player_z);
void world_draw();

