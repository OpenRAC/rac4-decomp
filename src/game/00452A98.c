/* cflags: @divpad */
/* C from the PAL source 004532C0.c) (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct {
    s32 x0;
    s32 x4;
    u8 x8;
    u8 pad9[3];
    s32 xC;
    u8 pad10[0x30];
} Ent;

extern s32 func_00472E70(s32, s32);
extern s32 func_00454480(s32, s32, f32);
extern f32 func_00472EB8(f32, f32);
extern void func_00452DC0(s32, s32 *, s32, s32, s32, s32);

void func_00452A98(s32 arg0, s32 *state, s32 n, s32 c0, s32 c1, s32 c2, s32 c3) {
    s32 j;
    s32 i;
    Ent *e;
    s32 a;
    s32 b;
    s32 *list;
    s32 *p;

    state[0] = 0x32;
    state[1] = func_00472E70(0, 0x32);
    state[2] = 3;
    *(f32 *)((u8 *)state + 0x90) = 2.0f;
    state[3] = 0;
    *(f32 *)((u8 *)state + 0x94) = 1.1f;
    *(f32 *)((u8 *)state + 0xA0) = 1.1f;
    state[0x98 / 4] = 0;
    state[0x9C / 4] = 0;
    j = 0;
    if (state[0xA4 / 4] > 0) {
        list = state + 4;
        do {
            p = &list[j];
            e = (Ent *)*p;
            for (i = 0; i < n; i++) {
                f32 t = (f32)i / (f32)(n - 1);
                a = func_00454480(c0, c2, t);
                b = func_00454480(c1, c3, t);
                e[i].x0 = func_00454480(a & 0xFF000000, a, func_00472EB8(1.0f, 1.15f));
                e[i].x4 = func_00454480(b & 0xFF000000, b, func_00472EB8(1.0f, 1.15f));
                e[i].x8 = 1;
                e[i].xC = 0;
            }
            j++;
        } while (j < state[0xA4 / 4]);
    }
    func_00452DC0(arg0, state, n, 0, 1, 0);
}
