/* Not matching yet: BYTES 15/284 (tools/try_func.py func_L07_004B6BA8 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x8C];
    void *fAC;
    u8 padB0[0xC];
    s16 fBC;
    u8 padBE[2];
    vu0_q fC0[3];
    vu0_q fF0;
} Moby;

extern s32 D_002235C0[2];
extern vu0_q D_0022CB80;
f32 D_00222034 = 0;
s32 D_0022203C = 0;
s32 D_00222038 = 0;
f32 D_00222030 = 0;
f32 D_0022202C = 0;
extern s32 func_00453C68(s32, s32, f32);
extern void func_0047B110(vu0_q, s32, f32, f32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r;
    vu0_q *unit = &r;

    r = v;
    vu0_normalize(unit);
    return r;
}

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Draws a glow at a point of the object, brighter the more the object faces away from the camera. */
void func_L07_004B6BA8(Moby *moby) {
    vu0_q position = moby->f10;
    vu0_q view;
    f32 facing;

    position = vu0_add_xyz(position, vu0_turn(*(vu0_q *)D_002235C0, moby->fC0));
    view = unit_of(vu0_sub_xyz(D_0022CB80, position));
    facing = dot(vu0_scale_xyz(moby->fC0[2], vu0_const_x(0xBF800000)), view);
    if (D_00222034 < facing) {
        func_0047B110(position, func_00453C68(D_0022203C, D_00222038, facing * facing), D_00222030, D_0022202C);
    }
}
