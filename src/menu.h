#pragma once
#include "tyra_glue.h"

enum MenuAction {
    MENU_NONE = 0,
    MENU_START_GAME,
    MENU_OPEN_OPTIONS
};

void menu_init();
void menu_update(const InputState& input);
void menu_draw();
MenuAction menu_consume_action();

