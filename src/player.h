#pragma once

struct Player {
    char name[24];
    float x, y, z;
    float yaw;
    int hp;
    int money;
    int wanted_level;
    bool on_bike;
    bool busted_intro;
};

extern Player g_player;

void player_init();
void player_run_airport_intro_busted();
void player_update_foot(float move_x, float move_z, bool sprint);

