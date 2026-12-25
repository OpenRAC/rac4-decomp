#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 D_003289E8[];
typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[8];
    s16 x80;
    u8 pad82[0x16E];
    u8 *x1F0;
} Hud;

extern Hud level_load_state;
extern s32 D_003DC000[];
extern u8 *D_002215E0;
extern s32 D_002215E8;
extern void transition_scene_free_mobys(void);
extern s32 func_004F6080(void);
extern void func_004F63D0(void);
extern s32 func_004F5F08(void);
extern void func_004F6030(s32);
extern void func_004F6B28(void);
extern void func_004F65B0(void (*)(void));
extern void func_004F6088(void);
extern void func_004F68E8(void);
extern void screen_fade_update(s32, s32, s32, s32);

// If the byte at D_003289E8+0x50 is set, runs a setup sequence once (until
// +0x51 is set); calls `screen_fade_update` with values from `level_load_state` and, when +0x51 is
// set, scales byte 7 of each 0x40-byte entry of D_002215E0 by 0x80 - [[`level_load_state`+0x1F0]+0x69].
void func_004F6D00(s32 arg) {
    s32 v;
    s32 a;
    u8 *q;
    u8 *end;

    if (D_003289E8[0x50] != 0) {
        transition_scene_free_mobys();
        if (func_004F6080() == 1) {
            func_004F63D0();
        }
        if (D_003289E8[0x51] == 0) {
            if (func_004F6080() > 0 && arg != 0) {
                D_003289E8[0x51] = 1;
                v = D_003DC000[0];
            } else {
                v = func_004F5F08();
            }
            func_004F6030(v);
            func_004F65B0(func_004F6B28);
            func_004F6088();
            func_004F68E8();
        }
    }
    if (D_003289E8[0x51] != 0) {
        screen_fade_update(level_load_state.x74, level_load_state.x80 + 1, 12, 0);
    } else {
        screen_fade_update(level_load_state.x74, level_load_state.x80, 12, 12);
    }
    if (D_003289E8[0x51] != 0) {
        a = 0;
        if (level_load_state.x1F0 != NULL) {
            a = 0x80 - level_load_state.x1F0[0x69];
        }
        end = D_002215E0 + D_002215E8 * 0x40 + 0x40;
        for (q = D_002215E0; q < end; q += 0x40) {
            if (!(q[1] & 0x80)) {
                q[7] = (q[7] * a) >> 7;
            }
        }
    }
}
