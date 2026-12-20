#include "menu.h"

static int s_selected = 0; // 0 = Jogar, 1 = Opcoes
static bool s_in_options = false;
static int s_volume = 80;
static int s_brightness = 50;
static MenuAction s_pending_action = MENU_NONE;

void menu_init() {
    s_selected = 0;
    s_in_options = false;
    s_pending_action = MENU_NONE;
}

void menu_update(const InputState& input) {
    if (!s_in_options) {
        if (input.up) s_selected = 0;
        if (input.down) s_selected = 1;

        if (input.cross) {
            s_pending_action = (s_selected == 0) ? MENU_START_GAME : MENU_OPEN_OPTIONS;
        }
    } else {
        if (input.cross) {
            s_in_options = false;
        }
    }
}

void menu_draw() {
    tyra_glue_log("========================================");
    tyra_glue_log("        OUTLAW LOGIC STUDIOS");
    tyra_glue_log("             SUN SUNNY 2");
    tyra_glue_log("========================================");
    if (!s_in_options) {
        tyra_glue_log(s_selected == 0 ? ">> JOGAR" : "   JOGAR");
        tyra_glue_log(s_selected == 1 ? ">> OPCOES" : "   OPCOES");
    } else {
        tyra_glue_log("[OPCOES] Audio/Brilho configurados.");
        (void)s_volume;
        (void)s_brightness;
    }
}

MenuAction menu_consume_action() {
    MenuAction out = s_pending_action;
    s_pending_action = MENU_NONE;
    return out;
}

