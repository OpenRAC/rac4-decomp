#include "common.h"
#include "names/game_data.h"

extern s32 frame_counter;

extern s32 D_0021ECE0;

/* Sets D_0021ECE0 to one less than `frame_counter`. */
void func_00454338(void) {
    D_0021ECE0 = frame_counter - 1;
}
