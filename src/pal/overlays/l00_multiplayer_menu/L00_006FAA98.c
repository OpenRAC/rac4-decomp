/* cflags: -mno-split-addresses */
/* PAL version of func_L00_006F6E68: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"

/* Walks a node list, dispatching on each node's state field. */
extern void func_L00_006F6E20(vu0_q *arg0, u8 *arg1, s32 arg2);

extern void *func_L00_006F69E0(void *);
extern s32 D_L00_00223284;
extern s32 D_0021E734;
extern s32 D_00222554;

void func_L00_006FAA98(void) {
    void *o;
    s32 st;
    s32 a2;
    s32 v;
    void *p;
    u8 b;

    u32 sentinel;
    s16 two, three;
    s32 cmpTwo, cmpThree, one;

    o = (void *)D_L00_00223284;
    if (o == 0) {
        return;
    }
    one = 1;
    cmpTwo = 2;
    three = 3;
    cmpThree = 3;
    sentinel = 0xFFFFFFFFU;
    two = 2;
    do {
        st = *(s16 *)((u8 *)o + 0xE);
        if (st == one) goto state1;
        if (st < 2) {
            if (st == 0) goto state0;
        } else {
            if (st == cmpTwo) goto state2;
            if (st == cmpThree) goto state3;
        }
        continue;

    state0:
            v = *(s32 *)((u8 *)o + 0x10) - 1;
            *(s32 *)((u8 *)o + 0x10) = v;
            if (v <= 0) {
                *(s16 *)((u8 *)o + 0xE) = one;
            }
            goto next;
    state1:
            if (*(void **)((u8 *)o + 0x18) != 0) {
                a2 = 0;
                if (D_0021E734 != st) {
                    v = *(s32 *)((u8 *)o + 0x28);
                    if ((u32)v != sentinel) {
                        a2 = D_00222554 + (v << 8);
                    }
                } else {
                    if (*(void **)((u8 *)o + 0x24) != 0) {
                        a2 = *(s32 *)((u8 *)*(void **)((u8 *)o + 0x24) + 0x2B0);
                    } else if (*(void **)((u8 *)o + 0x20) != 0) {
                        a2 = *(s32 *)((u8 *)*(void **)((u8 *)o + 0x20) + 0x2EF0);
                    }
                }
                func_L00_006F6E20((vu0_q *)((u8 *)*(void **)((u8 *)o + 0x18) + 0xA0), (u8 *)o, a2);
                *(s16 *)((u8 *)o + 0xE) = two;
            }
            goto next;
    state2:
            v = *(s32 *)((u8 *)o + 0x10) + 1;
            *(s32 *)((u8 *)o + 0x10) = v;
            if (v >= 0xFB) goto set3;
            p = *(void **)o;
            if (p == 0) {
                *(s16 *)((u8 *)o + 0xE) = three;
                goto next;
            }
            b = *(u8 *)((u8 *)p + 0x20);
            if (b == 0xFE) goto set3;
            if (b != 0xFD) goto next;
    set3:
            *(s16 *)((u8 *)o + 0xE) = three;
    next:
        o = *(void **)((u8 *)o + 0x3C);
        continue;
    state3:
        o = func_L00_006F69E0(o);
    } while (o != 0);
}
