#include "common.h"
#include "names/game.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[0x10];
    u128 position;
    u8 pad20[3];
    u8 opacity;
    u8 pad24[0x31 - 0x24];
    u8 visible;
    u8 pad32[2];
    u16 flags;
} Moby;

typedef struct {
    u8 pad0[0x74];
    s32 clock;
    u8 pad78[0x1FC - 0x78];
    Moby *x1FC;
} ScriptedScene;

extern ScriptedScene D_0023C100;
extern f32 D_002223E0;
s32 D_0021E2C4 = 0;

extern void func_L01_003DA310(u128, f32);
extern void func_L02_004E3940(u128, f32);
extern s32 timer_tick(s32 *);

/* Scripted scene step: fades one of the scene's mobys in, then from scene clock 100 hides it for
   about 60 frames behind spawned sparks and specks. */
void func_L15_00501AF8(void) {
    s32 i;

    D_0023C100.x1FC->flags |= 0x2000;
    if (D_0023C100.clock == 0x64) {
        D_0021E2C4 = 0x3C;
    }
    if (D_002223E0 >= 0.0f) {
        D_002223E0 = D_002223E0 - 0.05f;
    }
    if (D_0021E2C4 == 0) {
        if (D_0023C100.x1FC->opacity != 0x7F) {
            D_0023C100.x1FC->opacity += 4;
        }
    }
    if (D_0021E2C4 > 0) {
        D_0023C100.x1FC->visible = 0;
        D_0023C100.x1FC->opacity = 0;
        if (D_0023C100.clock % 10 == 0) {
            for (i = 0; i < 200; i++) {
                func_L01_003DA310(D_0023C100.x1FC->position, 1.0f);
            }
        }
        for (i = 0; (f32)i < (f32)((0x5A - D_0021E2C4) / 8) * 0.5f; i++) {
            func_L02_004E3940(D_0023C100.x1FC->position, 1.0f);
        }
        if (timer_tick(&D_0021E2C4)) {
            D_002223E0 = 0.6f;
            D_0023C100.x1FC->visible = 1;
            D_0023C100.x1FC->opacity = 3;
        }
    }
}
