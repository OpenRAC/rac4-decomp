/* cflags: -mno-split-addresses -mvu0-use-vf0-vf3 -ffast-math */
#include "common.h"
#include "vu0.h"

typedef struct {
    vu0_q edges[3];
    vu0_q point;
    u8 pad40[0x40];
} Spot;

typedef struct {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0x20 - 0x14];
    s32 *spots;
} SpotList;

extern Spot *D_00222DA0[1];
extern s32 func_00472590(s32, s32);
extern s32 func_0047BDC0(vu0_q, f32, f32 *);
extern void func_L01_0056E4B0(Spot *, void *, void *);

/* Adds y to all lanes and z to x. Only x, the sum of the three, is used. */
static __inline__ vu0_q sum_lanes(vu0_q v, vu0_q ones) {
    __asm__("vadday.xyzw ACC, %0, %0y\n\tvmaddz.x %0, %1, %0z" : "+j"(v) : "j"(ones));
    return v;
}

static __inline__ f32 total(vu0_q v, vu0_q ones) {
    vu0_q saved[1];
    v = sum_lanes(v, ones);
    saved[0] = v;
    return vu0_read_x(v);
}

/* Hands one of the listed spots on: a random one of those wholly in view, else of those partly in view, else of all. */
void func_L01_0056E278(SpotList *list, void *arg1, void *arg2) {
    s32 visible = 0;
    s32 visibleMask = 0;
    s32 near = 0;
    s32 nearMask = 0;
    s32 i;

    if ((u16)(list->count - 1) >= 31) {
        return;
    }
    for (i = 0; i < list->count; i++) {
        Spot *spot = &D_00222DA0[0][list->spots[i]];
        vu0_q ones = vu0_ones();
        f32 a = total(spot->edges[0], ones);
        f32 b = total(spot->edges[1], ones);
                s32 state;
        a = b < a ? b : a;
        b = total(spot->edges[2], ones);
        a = b < a ? b : a;
        state = func_0047BDC0(vu0_set_w(spot->point, vu0_w_float(a)), 64.0f, 0);
        if (state >= 0) {
            near++;
            nearMask |= 1 << i;
            if (state > 0) {
                visible++;
                visibleMask |= 1 << i;
            }
        }
    }
    if (near > 0) {
        s32 pick;
        s32 bit;
        if (visible <= 0) {
            visible = near;
            visibleMask = nearMask;
        }
        pick = func_00472590(0, visible - 1);
        bit = 0;
        while (pick != -1) {
            pick -= (visibleMask >> bit) & 1;
            if (pick != -1) {
                bit++;
            }
        }
        func_L01_0056E4B0(&D_00222DA0[0][list->spots[bit]], arg1, arg2);
    } else {
        func_L01_0056E4B0(&D_00222DA0[0][list->spots[func_00472590(0, list->count - 1)]], arg1, arg2);
    }
}
