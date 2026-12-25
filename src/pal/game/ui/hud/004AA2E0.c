/* cflags: -ffast-math */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

#define MAX(a, b) ((a) > (b) ? (a) : (b))

typedef struct {
    u8 pad0[0x18];
    u8 x18;
    u8 pad19[3];
    f32 x1C;
    u8 pad20[0xC];
    u8 x2C;
    u8 pad2D[0xB];
    f32 x38[9];
    u8 pad5C[0x24];
    s32 x80;
    u8 pad84[8];
    s32 x8C;
    u8 pad90[8];
    s32 x98;
    u8 pad9C[4];
    s32 xA0;
    u8 padA4[0x14];
} State;

typedef struct {
    u8 pad0[0x2F10];
    s32 x2F10;
} Player;

extern State D_00308208[];
extern s32 control_layout[];
extern s32 D_003D17A8[];
extern s32 D_003D1810[][8];
extern s32 D_00221750;
extern s32 is_online_game;

extern s32 func_00506BB8(void);
extern s32 func_004A9370(void);
extern Player *func_00511CC0(s32);
extern f32 func_004543B8(f32);
extern f32 math_cos(f32);
extern f32 func_00475FB0(f32, f32, f32);
extern s32 func_004A2798(s32 *, s32);
extern s32 func_005064A8(s32, f32);
extern s32 func_005063C0(s32, u32);
extern s32 func_00453CE8(s32 *);
extern s32 func_00498E90(s32, s32);
extern void func_004985F0(s32);
extern f32 func_004760C0(f32 *, f32, f32, f32);
extern u32 func_004996F8(s32, s32);

/* Updates the quick select wheel: highlights the entry chosen by the stick, equips on change,
   pulses the hint and fades each entry. */
void func_004AA2E0(void) {
    s32 idx;
    State *s;
    s32 dir;
    Player *p;
    f32 t;
    f32 a;
    s32 i;
    s32 h;

    idx = func_00506BB8();
    s = (State *)((u32)D_00308208 + (u32)idx * 0xB8);
    dir = func_004A9370();
    p = func_00511CC0(idx);
    if (control_layout[p->x2F10] != 0) {
        s->x2C = 0x13;
    } else {
        s->x2C = 0x15;
    }
    if (s->x18 != 0) {
        a = 0.0f;
        t = MAX(a, s->x1C + 0.02f);
        s->x1C = t;
        t = math_cos(func_004543B8(t * 6.28218508f));
        a = func_00475FB0(a, 1.0f, (t + 1.0f) * 0.5f);
        func_005064A8(func_004A2798(&D_00221750, 0x23), a);
    }
    if (dir != 4) {
        s->xA0 = 100000000;
    } else if (func_00453CE8(&s->xA0) == 0) {
        dir = s->x80;
    }
    if (dir != s->x80) {
        if (func_00498E90(idx, D_003D1810[s->x8C][D_003D17A8[dir]]) != 0) {
            s->x80 = dir;
            func_004985F0(0x18);
            D_00308208[idx].x98 |= 9;
        }
    }
    s->x38[s->x80] = 1.0f;
    for (i = 0; i < 9; i++) {
        if ((is_online_game == 1 && s->x8C == 1 && i != s->x8C && i != 4) ||
            (i != 4 && D_003D1810[s->x8C][D_003D17A8[i]] == 0)) {
            func_005063C0(func_004A2798(&D_00221750, i + 6), 0x80404040);
            func_005064A8(func_004A2798(&D_00221750, i + 6), 1.0f);
        } else {
            if (s->x80 != i) {
                func_004760C0(&s->x38[i], 0.0f, 0.1f, 0.05f);
            }
            h = func_004A2798(&D_00221750, i + 6);
            func_005063C0(h, func_004996F8(idx, 0));
            func_005064A8(func_004A2798(&D_00221750, i + 6), s->x38[i]);
        }
    }
}
