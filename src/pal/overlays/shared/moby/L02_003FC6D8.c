/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 p0[0x2C];
    u8 hit;
    u8 p2D[0x70 - 0x2D];
    f32 scale;
    u8 p74[0xC0 - 0x74];
    vu0_q fC0;
} Moby;

typedef struct {
    u8 p0[0x3C];
    Moby *moby;
} Record;

typedef struct {
    u8 p0[0x10];
    vu0_q dir;
    u8 p20[9];
    u8 power;
} Hit;

extern f32 D_002213EC[2];
extern Record D_002424C0[];
extern s32 explosion_spawn(vu0_q, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32,
                         s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern void func_0046C6B0(Moby *);
extern void func_0046CAB8(Moby *, s32 *, s32 *);
extern f32 func_00472EB8(f32, f32);
extern Hit *moby_damage_get(Moby *, s32, s32);
extern void func_0047BC58(Moby *, s32, vu0_q, f32, f32, f32, f32, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 func_004E2EF0(s32, s32, Moby *);
extern vu0_q vector_limit_length(vu0_q, f32);
extern void func_L00_005F32B0(Moby *);
extern void func_L01_0055DE78(vu0_q, vu0_q, s32, s32, s32, f32, f32, f32);
extern vu0_q func_L01_005A32E0(Moby *, vu0_q, f32, f32, f32);
extern void shard_burst_spawn(Moby *, vu0_q, f32, s32, s32, vu0_q, f32, f32, f32, s32, void *, s32);

/* The hit an object took last, if the record is still its own. */
static __inline__ Hit *last_hit(Moby *moby) {
    if (moby->hit == 0xFF || (&D_002424C0[0] + moby->hit)->moby != moby) {
        return 0;
    }
    return moby_damage_get(moby, 0xFFFFFFF, 0);
}

/* A random value within a part of another. */
static __inline__ f32 about(f32 value, f32 part) {
    part = value * part;
    return func_00472EB8(value - part, value + part);
}

/* Breaks an object that was hit: throws its pieces the way of the blow, with smoke and splinters where there is time for them.
 * pos is read before it is set, as on the disc: the lq $a1 in front of func_L01_005A32E0. */
void func_L02_003FC6D8(Moby *moby) {
    Hit *hit = last_hit(moby);

    if (hit != 0) {
        vu0_q saved[2];
        vu0_q blow = vector_limit_length(vu0_resize_copy_in(hit->dir, about(hit->power * 10.0f, 0.25f) * 0.020000001f, saved), 0.34000003f);
        vu0_q pos;
        vu0_q dir, drift;
        s32 kind, count;

        func_0046CAB8(moby, &kind, &count);
        if (D_002213EC[0] < 0.9f) {
            dir = moby->fC0;
            dir = vu0_scale_xyz(dir, vu0_const_x(0x3DCCCCCE));
            pos = func_L01_005A32E0(moby, pos, moby->scale * 7.0f, 0.0f, moby->scale * 16.0f);
            {
                /* FAKEMATCH: where pos is. A nested function, only so that pos lives on the stack and the call above writes straight into it. */
                __inline__ vu0_q place(void) {
                    return pos;
                }

                shard_burst_spawn(moby, place(), moby->scale * 2.5f, 24, 1, dir, 2.0f, 0.5f, 1.5f, 0x50404040, 0, 180);
                dir = vu0_add_z(dir, vu0_const_x(0x3E19999A));
                dir = vu0_scale_xyz(dir, vu0_const_x(0x3E800000));
                func_L01_0055DE78(place(), dir, 10, 0x80808080, 0, 0.008f, 1.0f, 1.03f);
                drift = moby->fC0;
                drift = vu0_scale_xyz(drift, vu0_const_x(0x3CF5C290));
                pos = func_L01_005A32E0(moby, place(), moby->scale * 5.5f, 0.0f, moby->scale * 16.0f);
                explosion_spawn(place(), 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 0, moby->scale * 3.0f, 0.0f, 0.0f, 2.0f, 0, 1, 1, 0, 0, 0,
                              0x80800, 0, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080, 0x808080,
                              0x808080, 0, 0, 0, drift);
            }
        }
        func_0047BC58(moby, kind, blow, 3.0f, 5.0f, 3.0f, 5.0f, 0xFF, 180, 0, 0, 25.0f, -1.0f, 1.0f, 1.0f, 35, 0, 3, 0, 0);
        func_L00_005F32B0(moby);
        func_004E2EF0(0, 0, moby);
        func_0046C6B0(moby);
    }
}
