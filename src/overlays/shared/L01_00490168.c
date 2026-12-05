#include "common.h"

extern void func_L01_0044AA78(void *object, s32 value, f32 timer);
extern void func_L01_0056E630(void *, s16);
extern s32 D_222D14;
extern s32 D_222D60;
extern u16 *D_28BFE0[];

typedef struct {
    s32 slot[4];
    s32 list[8];
    s32 pad30[4];
    s32 f40;
} Type1;

/* updates the active entries of an object's slot list, then recurses on child objects */
void func_L01_00490168(void *arg0) {
    s32 i;
    s32 j;
    Type1 *state;
    s32 *q;
    u16 *p;
    u8 *entry;
    u8 *obj;
    s32 idx;
    s32 t;

    state = *(Type1 **)((u8 *)arg0 + 0xAC);
    for (i = 0; i < 4; i++) {
        if (state->slot[i] != -1) {
            p = D_28BFE0[state->slot[i]];
            while ((state->slot[i] & 0xFF) != 0xFF && state->slot[i] <= D_222D60 && p != 0) {
                if (((s16 *)p)[-1] < 0 && p != D_28BFE0[state->slot[i]]) break;
                entry = (u8 *)(D_222D14 + ((*p & 0x7FFF) << 8));
                if (entry == 0) break;
                p++;
                func_L01_0044AA78(entry, state->f40, 0.0f);
            }
        }
    }
    q = state->list;
    for (j = 0; j < 8; j++) {
        idx = *q++;
        if (idx != -1) {
            obj = (u8 *)((idx << 8) + D_222D14);
            t = *(s16 *)(obj + 0xBC);
            if (t == 0x20F0) {
                func_L01_0044AA78(obj, state->f40, 0.0f);
            } else if (t == 0x24AE) {
                func_L01_0056E630(obj, -1);
            } else if (t == 0x2140) {
                func_L01_00490168(obj);
            }
        }
    }
}
