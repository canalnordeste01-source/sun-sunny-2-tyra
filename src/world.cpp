#include "tyra_glue.h"
#include "menu.h"
#include "player.h"
#include "bike.h"
#include "traffic.h"
#include "world.h"

enum GameState {
    STATE_MENU = 0,
    STATE_ALLEY_INTRO,
    STATE_OPEN_WORLD
};

#if 0
int main() {
    tyra_glue_init();
    menu_init();
    player_init();

    GameState state = STATE_MENU;
    int ticks = 0;

    while (1) {
        InputState input{};
        tyra_glue_poll_input(&input);

        tyra_glue_begin_frame();

        switch (state) {
            case STATE_MENU: {
                menu_update(input);
                menu_draw();
                if (menu_consume_action() == MENU_START_GAME) {
                    player_run_airport_intro_busted();
                    world_init_alley();
                    bike_init_at(0.0f, 0.0f, 4.0f);
                    state = STATE_ALLEY_INTRO;
                }
                break;
            }

            case STATE_ALLEY_INTRO: {
                if (!g_player.on_bike && input.triangle) {
                    g_player.on_bike = true;
                }
                bike_update(input.move_x, input.pedal, input.hop);
                world_update_alley(g_player.x, g_player.z, g_player.on_bike);
                world_draw();

                if (g_alley_exit_triggered || ticks > 120) {
                    world_enter_sun_city();
                    state = STATE_OPEN_WORLD;
                }
                break;
            }

            case STATE_OPEN_WORLD: {
                bike_update(input.move_x, input.pedal, input.hop);
                world_update_sun_city(g_player.z);
                world_draw();
                break;
            }
        }

        tyra_glue_end_frame();
        ticks++;
    }

    return 0;
}
#endif


WorldZone g_zone = ZONE_ALLEY;
bool g_alley_exit_triggered = false;

void world_init_alley() {}
void world_update_alley(float player_x, float player_z, bool on_bike) {
    (void)player_x;
    (void)player_z;
    (void)on_bike;
}
void world_enter_sun_city() {}
void world_update_sun_city(float player_z) {
    if (player_z < -120.0f) { /* cruzamento / rampa Sun City */ }
    extern float g_player_x; if (g_player_x < -14.0f) g_player_x = -14.0f; if (g_player_x > 14.0f) g_player_x = 14.0f;
    (void)player_z;
}
void world_draw() {}
