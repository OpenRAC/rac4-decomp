#include "common.h"
typedef struct { s32 a; s32 b; u8 c; u8 pad[3]; } Entry;
typedef struct { s32 a; s32 b; s32 id; } Slot;
typedef struct {
    u8 pad0[0x14];
    f32 f14;
    f32 f18[4];
    s32 t28[4];
    f32 f38[4];
    s32 t48[4];
    s32 v58;
    f32 f5C;
    s32 v60;
} Hud;
extern Entry D_003D9318[];
extern Slot D_003D1AE8[];
extern s32 D_002217B0;
extern Hud D_003093A0[];
extern s32 D_0021EE54;
extern s32 D_0021EE58;
/* Parameter order as in src/game/004A8280.c (the float goes in $f12 either way). */
extern s32 func_00498670(f32 *a, s32 b, f32 x, s32 c);
extern u32 func_004989C0(s32 a0, s32 a1);
extern s32 func_004A1A60(s32 *arg0, s32 arg1);
extern u8 func_004AE820(s32 arg0);
extern u32 func_004AED30(s32 arg0);
extern s32 func_00505328(s32 handle, u32 value);
extern s32 func_005056C8(s32 handle, s32 a, s32 b, s32 c, s32 d);
extern s32 func_00505B20(void);

/* Fades the four HUD rows of the current player and draws its bottom panel. */
void func_004AFD10(void)
{
    s32 r = func_00505B20();
    Hud *h = &D_003093A0[r];
    s32 i;
    s32 c;
    s32 c2;
    s32 target;

    for (i = 0; i < 4; i++) {
        if (func_004AE820(i)) {
            func_00505328(func_004A1A60(&D_002217B0, D_003D1AE8[i].b), 0x40000000);
            continue;
        }
        c = func_004AED30(i);
        if (h->t28[i] != 0) {
            h->t28[i]--;
            c = func_00498670(&h->f18[i], c, 0.2f, func_004989C0(r, 1));
        }
        func_00505328(func_004A1A60(&D_002217B0, D_003D1AE8[i].id), c);
        c = 0x40000000;
        if (D_003D9318[i].a == 1) {
            h->t48[i] = 0;
        } else if (h->t48[i] != 0) {
            h->t48[i]--;
            c = func_00498670(&h->f38[i], 0x40000000, 0.05f, 0x80FFFFFF);
        }
        func_00505328(func_004A1A60(&D_002217B0, D_003D1AE8[i].b), c);
    }
    c = func_004989C0(r, 1);
    c2 = func_004989C0(r, 2);
    if (h->f5C >= 1.0f) {
        target = func_004989C0(r, 3);
        c = func_00498670(&h->f14, c, 0.04f, target);
        if ((D_0021EE54 != 0 || D_0021EE58 != 1) && D_003D9318[2].a == 12) {
            func_00505328(func_004A1A60(&D_002217B0, D_003D1AE8[2].b), c);
        }
    }
    if (h->v58 == 0) {
        func_005056C8(func_004A1A60(&D_002217B0, 6), c2, c, c2, c);
    } else {
        func_005056C8(func_004A1A60(&D_002217B0, 6), c, c, c2, c2);
    }
}
