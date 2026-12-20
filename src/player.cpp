#include "player.h"
#include "tyra_glue.h"
#include <string.h>

Player g_player;

void player_init() {
    memset(&g_player, 0, sizeof(Player));
    strcpy(g_player.name, "Leo Vance");
    g_player.hp = 100;
    g_player.money = 500;
    g_player.wanted_level = 0;
    g_player.on_bike = false;
    g_player.busted_intro = false;
}

void player_run_airport_intro_busted() {
    tyra_glue_log("[INTRO] Saida do aeroporto: viatura fecha Leo Vance.");
    tyra_glue_log("[INTRO] Policiais confiscam a grana e jogam Leo no beco.");
    g_player.money = 0;
    g_player.wanted_level = 0;
    g_player.busted_intro = true;
    g_player.on_bike = false;
    g_player.x = 0.0f;
    g_player.y = 0.0f;
    g_player.z = 0.0f;
}

void player_update_foot(float move_x, float move_z, bool sprint) {
    float speed = sprint ? 0.35f : 0.18f;
    g_player.x += move_x * speed;
    g_player.z += move_z * speed;
}

