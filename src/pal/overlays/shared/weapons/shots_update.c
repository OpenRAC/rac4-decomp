/* cflags: -mno-split-addresses */
/* PAL version of func_L00_006F6E68: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

/* Walks a node list, dispatching on each node's state field. */
extern void shot_dispatch_handler(vu0_q *arg0, u8 *arg1, s32 arg2);

extern void *shot_free(void *);
extern s32 active_shot_head;
extern s32 D_0021E734;
extern s32 moby_array;

/* Advances every active shot through its states: wait out a delay, call the kind handler, stay
   alive up to 300 ticks or until its object is removed, then return it to the free list. */
void shots_update(void) {
    void *shot;
    s32 state;
    s32 target;
    s32 v;
    void *p;
    u8 b;

    u32 sentinel;
    s16 two, three;
    s32 cmpTwo, cmpThree, one;

    shot = (void *)active_shot_head;
    if (shot == 0) {
        return;
    }
    one = 1;
    cmpTwo = 2;
    three = 3;
    cmpThree = 3;
    sentinel = 0xFFFFFFFFU;
    two = 2;
    do {
        state = *(s16 *)((u8 *)shot + 0xE);
        if (state == one) goto state1;
        if (state < 2) {
            if (state == 0) goto state0;
        } else {
            if (state == cmpTwo) goto state2;
            if (state == cmpThree) goto state3;
        }
        continue;

    state0:
            v = *(s32 *)((u8 *)shot + 0x10) - 1;
            *(s32 *)((u8 *)shot + 0x10) = v;
            if (v <= 0) {
                *(s16 *)((u8 *)shot + 0xE) = one;
            }
            goto next;
    state1:
            if (*(void **)((u8 *)shot + 0x18) != 0) {
                target = 0;
                if (D_0021E734 != state) {
                    v = *(s32 *)((u8 *)shot + 0x28);
                    if ((u32)v != sentinel) {
                        target = moby_array + (v << 8);
                    }
                } else {
                    if (*(void **)((u8 *)shot + 0x24) != 0) {
                        target = *(s32 *)((u8 *)*(void **)((u8 *)shot + 0x24) + 0x2B0);
                    } else if (*(void **)((u8 *)shot + 0x20) != 0) {
                        target = *(s32 *)((u8 *)*(void **)((u8 *)shot + 0x20) + 0x2EF0);
                    }
                }
                shot_dispatch_handler((vu0_q *)((u8 *)*(void **)((u8 *)shot + 0x18) + 0xA0), (u8 *)shot, target);
                *(s16 *)((u8 *)shot + 0xE) = two;
            }
            goto next;
    state2:
            v = *(s32 *)((u8 *)shot + 0x10) + 1;
            *(s32 *)((u8 *)shot + 0x10) = v;
            if (v >= 0xFB) goto set3;
            p = *(void **)shot;
            if (p == 0) {
                *(s16 *)((u8 *)shot + 0xE) = three;
                goto next;
            }
            b = *(u8 *)((u8 *)p + 0x20);
            if (b == 0xFE) goto set3;
            if (b != 0xFD) goto next;
    set3:
            *(s16 *)((u8 *)shot + 0xE) = three;
    next:
        shot = *(void **)((u8 *)shot + 0x3C);
        continue;
    state3:
        shot = shot_free(shot);
    } while (shot != 0);
}
