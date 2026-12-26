#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    s32 f0;
    s32 end_time;
    u8 pad8[0x10];
} Type1;

typedef struct {
    u8 pad0[4];
    void *quad_screen;
    void *picture;
    void *fC;
    u8 show_noise;
    u8 f11;
} Type2;

typedef struct {
    u8 pad0[0x74];
    s32 time;
} Type3;

extern void func_L00_0066CD78(s32);
extern void func_L00_006846D0(s32);
extern void level_sound_slot_stop(s32);
extern s32 level_sound_slot_is_playing(s32);
extern Type2 D_0022C690[];
extern Type3 scripted_scene[];
extern u8 D_004C2710[];
extern Type1 scene_screen_stage_table[];
extern u8 D_004C27C0[];
s32 D_002220A4 = 0;
s32 scene_screen_current_stage = 0;

// Pick the stage entry for the current value and toggle flags accordingly
void scene_screen_select_stage(void) {
    s32 i;

    D_0022C690[0].quad_screen = D_004C2710;
    D_0022C690[0].fC = D_004C27C0;
    for (i = 0; i < 14; i++) {
        if (!(scene_screen_stage_table[i].end_time < scripted_scene[0].time)) {
            D_0022C690[0].picture = &scene_screen_stage_table[i];
            break;
        }
    }
    if (level_sound_slot_is_playing(1) == 0) {
        func_L00_006846D0(1);
    }
    if (scene_screen_current_stage != i) {
        func_L00_006846D0(0);
        scene_screen_current_stage = i;
    }
    if (i == 2 || i == 6 || i == 8 || i == 10 || i == 12) {
        D_0022C690[0].show_noise = 1;
        D_0022C690[0].f11 = 1;
        if (level_sound_slot_is_playing(3) == 0) {
            func_L00_006846D0(3);
        }
    } else if (i == 13) {
        if (level_sound_slot_is_playing(3) != 0) {
            level_sound_slot_stop(3);
        }
        D_0022C690[0].show_noise = 0;
        D_0022C690[0].f11 = 0;
        if (level_sound_slot_is_playing(4) == 0) {
            func_L00_006846D0(4);
        }
    } else {
        if (level_sound_slot_is_playing(3) != 0) {
            level_sound_slot_stop(3);
        }
        D_0022C690[0].show_noise = 0;
        D_0022C690[0].f11 = 0;
        if (D_002220A4 != 0) {
            func_L00_0066CD78(D_002220A4);
        }
    }
    if ((u32)(scripted_scene[0].time - 111) < 89 && level_sound_slot_is_playing(6) == 0) {
        func_L00_006846D0(6);
    } else if (scripted_scene[0].time >= 201 && level_sound_slot_is_playing(6) != 0) {
        level_sound_slot_stop(6);
    }
}
