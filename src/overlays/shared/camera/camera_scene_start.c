#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern s32 func_L00_006F3958(void *);
extern void camera_scene_reset(s32 arg0);
extern s32 level_camera_records_short;
extern s32 hero_pointers_short[];

/* Counts the heroes and those of them that are out (no health, in one of a set of states, or
   otherwise flagged). Unless all are out, calls `camera_scene_reset` and sets the byte at +0x105 of
   the slot's state, clearing +0x106. */
void camera_scene_start(s32 slot_index) {
    u8 *hero;
    u8 *state;
    s32 i;
    s32 out_count;
    s32 hero_count;
    s32 t;
    const s32 a = 0x94, b = 0x99;

    state = *(u8 **)(level_camera_records_short + slot_index * 0x20 + 0x1C);
    hero_count = 0;
    out_count = 0;
    for (i = 0; hero = (u8 *)hero_pointers_short[i], i < 10; i++) {
        if (hero != 0) {
            if (*(s16 *)(hero + 0x420) == 0) {
                if (*(f32 *)(hero + 0x2E20) <= 0.0f || (t = *(s32 *)(hero + 0x25CC), t == 0x39) || t == 0x68 || t == 0x6A || t == 0x76 || t == 0x7A || t == 0x7B || t == 0x7E || t == 0x7F || t == a || t == b || func_L00_006F3958(hero) != 0 || hero[0x433] != 0) {
                    out_count++;
                }
            }
            hero_count++;
        }
    }
    if (out_count != hero_count) {
        camera_scene_reset(slot_index);
        state[0x106] = 0;
        state[0x105] = 1;
    }
}
