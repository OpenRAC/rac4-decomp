/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x70];
    u8 f70;
    u8 pad71[7];
    s32 f78;
    f32 f7C;
    vu0_q f80;
    vu0_q f90;
} Part;

typedef struct {
    vu0_q f0;
    u16 f10;
    u16 f12;
    f32 f14;
    u8 f18;
    u8 f19;
    s16 f1A;
    s32 f1C;
    f32 f20;
    u16 f24;
    u16 f26;
    f32 f28;
    s32 f2C;
    f32 f30;
    s32 f34;
    u8 f38;
} Vars;

typedef struct {
    vu0_q f0;
    vu0_q f10;
    vu0_q f20;
    f32 f30;
    f32 f34;
    f32 f38;
    s32 f3C;
    u16 f40;
    u16 f42;
    u8 pad44[0x68 - 0x44];
    s32 f68;
    u16 f6C;
    u16 f6E;
    s32 f70;
    f32 f74;
} Params;

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
    u8 pad20[0x98 - 0x20];
    s32 f98;
    u8 pad9C[0x10];
    Vars *fAC;
} Object;

extern void func_0047B9B8(Object *, s32);
extern void func_00472798(vu0_q *, f32, f32);
extern f32 rand_range(f32, f32);

static __inline__ vu0_q dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q r = vu0_reduce_xyz(vu0_mul(a, b), vu0_ones());

    saved[0] = r;
    return r;
}

static __inline__ vu0_q length(vu0_q v) {
    vu0_q saved[2];
    vu0_q r = vu0_reduce_xyz(vu0_square(v), vu0_ones());

    __asm__("vsqrt Q, %0x" : : "j"(r));
    saved[0] = r;
    __asm__("vwaitq");
    __asm__("vaddq.x %0, $vf0, Q" : "+j"(r));
    saved[1] = r;
    return r;
}

/* Starts a burst of up to the given count of pieces with random velocities on one side of a
   plane, from the settings block. */
void func_004300D0(Object *moby, Params *settings, vu0_q *normal, s32 count) {
    Vars *vars = moby->fAC;
    s32 i;

    func_0047B9B8(moby, 0);
    moby->f10 = settings->f0;
    vars->f38 = 0;
    if (normal != 0) {
        vars->f0 = *normal;
        vars->f38 = 1;
    } else {
        vars->f0 = settings->f20;
    }
    vars->f1A = 0;
    vars->f19 = count;
    vars->f18 = count;
    for (i = 0; i < vars->f18; i++) {
        Part *part = (Part *)((u8 *)vars + i * 0x30);

        part->f70 = 1;
        part->f80 = moby->f10;
        part->f78 = 0;
        func_00472798(&part->f90, settings->f34 * 0.6f, settings->f34);
        if (vu0_read_x(dot(part->f90, vars->f0)) < 0.0f) {
            part->f90 = vu0_scale_xyz(part->f90, vu0_lit_x(-1.0f));
        }
        vu0_store_x(&part->f7C, length(part->f90));
    }
    vars->f24 = settings->f6C;
    vars->f26 = settings->f6E;
    vars->f20 = settings->f38;
    vars->f1C = settings->f68;
    vars->f14 = settings->f30;
    vars->f12 = settings->f40;
    vars->f10 = settings->f42;
    vars->f28 = vars->f20 * rand_range(6.0f, 8.0f);
    if (settings->f74 == -1.0f) {
        vars->f30 = settings->f34 * 1.6f;
    } else {
        vars->f30 = settings->f74;
    }
    moby->f98 = 0;
}
