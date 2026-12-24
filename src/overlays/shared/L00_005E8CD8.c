/* cflags: -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0xE4];
    f32 fE4;
} Ground;

typedef struct {
    u8 pad0[0x1C];
    Ground *f1C;
} Vars;

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    vu0_q f10;
    u8 pad20[0x34 - 0x20];
    u16 f34;
    u16 f36;
    u8 pad38[0x78 - 0x38];
    f32 f78;
    f32 f7C;
    u8 pad80[0xAC - 0x80];
    Vars *fAC;
    u8 padB0[0x10];
    vu0_q fC0[3];
} Object;

typedef struct {
    vu0_q q;
} Vec;

extern s32 func_00441088(Vec *, Vec *, s32, s32, s32);
extern vu0_q D_0023EB60[];

static __inline__ vu0_q dot(vu0_q a, vu0_q b, vu0_q *saved) {
    vu0_q r = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = r;
    return r;
}

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ f32 larger(f32 a, f32 b) {
    return a < b ? b : a;
}

/* Finds the ground below the object: its height above it and the size of its shadow; 0 if none. */
s32 func_L00_005E8CD8(Object *o) {
    vu0_q saved[1];
    Vec low[1], high[1], start[1], end[1];

    if (!(o->f36 & 0x40)) {
        if (o->fAC != 0 && (o->f34 & 0x20) && o->fAC->f1C != 0) {
            f32 ground = o->fAC->f1C->fE4;

            if (ground != 0.0f) {
                o->f78 = ground - vu0_lane_z(o->f10);
                o->f7C = larger(o->fC * 0.000244140625f, 0.2f);
                return 1;
            }
            o->f78 = 0.0f;
            o->f7C = 0.0f;
            return 0;
        }
        low->q = o->f10;
        high->q = o->f10;
        low->q = vu0_sub_z(low->q, vu0_const_x(0x41800000));
        high->q = vu0_add_z(high->q, vu0_const_x(0x3F000000));
        low->q = max_z(low->q, vu0_const_x(0x3F000000));
        if (!func_00441088(high, low, 0x22, 0, 0)) {
            o->f78 = 0.0f;
            o->f7C = 0.0f;
            return 0;
        }
        o->f78 = vu0_lane_z(D_0023EB60[0]) - vu0_lane_z(o->f10);
        o->f7C = larger(o->fC * 0.000244140625f, 0.2f);
    } else {
        u32 axes = (u32)o->fC0;
        vu0_q sum;

        start->q = vu0_scale(*(vu0_q *)o, vu0_const_x(0x3A800000));
        end->q = vu0_scale_xyz(*(vu0_q *)(axes + 0x20), vu0_const_x(0xC1000000));
        end->q = vu0_add_xyz(start->q, end->q);
        if (!func_00441088(start, end, 0x22, 0, 0)) {
            o->f78 = 0.0f;
            o->f7C = 0.0f;
            return 0;
        }
        sum = dot(vu0_sub_xyz(D_0023EB60[0], o->f10), *(vu0_q *)(axes + 0x20), saved);
        o->f7C = 0.2f;
        vu0_store_x(&o->f78, sum);
    }
    return 1;
}
