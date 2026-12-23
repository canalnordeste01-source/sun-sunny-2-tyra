#pragma once

struct InputState {
    float move_x;
    float move_z;
    bool up;
    bool down;
    bool cross;
    bool triangle;
    bool pedal;
    bool hop;
    bool sprint;
};

void tyra_glue_init();
void tyra_glue_poll_input(InputState* out);
void tyra_glue_begin_frame();
void tyra_glue_end_frame();
void tyra_glue_log(const char* msg);


void tyra_glue_draw_box(float cx, float cy, float cz, float sx, float sy, float sz, float yaw);
