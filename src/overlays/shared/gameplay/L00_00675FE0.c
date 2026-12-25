/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/resident_data.h"

s32 D_0021FFD4 = 0;
extern void *D_0021DDCC[];
extern s32 game_frame_count;
extern s32 D_0021DA70;

/* Count frames in D_0021FFD4 while the entry at D_0021DDCC has all five float fields zero; bump two counters. */
void func_L00_00675FE0(void) {
    u8 *temp_v1;

    temp_v1 = D_0021DDCC[0];
    if (*(s32 *)(temp_v1 + 0x1A0) != 0) {
        D_0021FFD4 = 0;
    } else if (*(f32 *)(temp_v1 + 0x108) != 0.0f) {
        D_0021FFD4 = 0;
    } else if (*(f32 *)(temp_v1 + 0x10C) != 0.0f) {
        D_0021FFD4 = 0;
    } else if (*(f32 *)(temp_v1 + 0x100) != 0.0f) {
        D_0021FFD4 = 0;
    } else if (*(f32 *)(temp_v1 + 0x104) != 0.0f) {
        D_0021FFD4 = 0;
    } else {
        D_0021FFD4 = D_0021FFD4 + 1;
    }
    game_frame_count = game_frame_count + 1;
    D_0021DA70 = D_0021DA70 + 1;
}
