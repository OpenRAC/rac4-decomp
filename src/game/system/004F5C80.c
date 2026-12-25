#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0x69];
    u8 f69;
} Type2;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
    u8 pad78[0x80 - 0x78];
    s16 f80;
    u8 pad82[0x1F0 - 0x82];
    Type2 *f1F0;
} Type3;

typedef struct {
    u8 pad0[0x50];
    u8 f50;
    u8 f51;
} Type4;

typedef struct {
    u8 f0;
    u8 f1;
    u8 pad2[5];
    u8 f7;
    u8 pad8[0x38];
} Type5;

extern Type3 level_load_state;
extern Type4 D_003289E8;
extern s32 D_003DBFC0[];
extern u32 D_002214E0;
extern s32 D_002214E8;

extern void transition_scene_free_mobys(void);
extern s32 func_004F4E88(void);
extern void func_004F4FB0(s32 a0);
extern s32 func_004F5000(void);
extern void func_004F5008(void);
extern void screen_fade_update(s32 a0, s32 a1, s32 a2, s32 a3);
extern void func_004F5350(void);
extern void func_004F5530(void *a0);
extern void func_004F5868(void);
extern void func_004F5AA8(void);

/* Handles what follows a frame of the transition scene: when it has ended, frees it and starts
   the next one, then sets the screen fade and, in the final scene, dims the particles with the
   first object. */
void func_004F5C80(s32 allow_final)
{
    s32 header_index;
    s32 alpha_scale;
    u32 p;
    u32 base;
    u32 end;

    if (D_003289E8.f50 != 0) {
        transition_scene_free_mobys();
        if (func_004F5000() == 1) {
            func_004F5350();
        }
        if (D_003289E8.f51 == 0) {
            if (func_004F5000() > 0 && allow_final != 0) {
                D_003289E8.f51 = 1;
                header_index = D_003DBFC0[0];
            } else {
                header_index = func_004F4E88();
            }
            func_004F4FB0(header_index);
            func_004F5530(func_004F5AA8);
            func_004F5008();
            func_004F5868();
        }
    }
    if (D_003289E8.f51 != 0) {
        screen_fade_update(level_load_state.f74, level_load_state.f80 + 1, 15, 0);
    } else {
        screen_fade_update(level_load_state.f74, level_load_state.f80, 15, 15);
    }
    if (D_003289E8.f51 != 0) {
        alpha_scale = 0;
        if (level_load_state.f1F0 != NULL) {
            alpha_scale = 0x80 - level_load_state.f1F0->f69;
        }
        base = D_002214E0;
        end = base + (D_002214E8 << 6) + 0x40;
        for (p = base; p < end; p += 0x40) {
            if (!(((u8 *)p)[1] & 0x80)) {
                ((u8 *)p)[7] = (((u8 *)p)[7] * alpha_scale) >> 7;
            }
        }
    }
}
