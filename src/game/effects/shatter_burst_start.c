/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x70];
    u8 active;
    u8 pad71[7];
    s32 f78;
    f32 speed;
    vu0_q position;
    vu0_q velocity;
} ShatterPiece;

typedef struct {
    vu0_q plane_normal;
    u16 f10;
    u16 f12;
    f32 f14;
    u8 piece_count;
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
    u8 has_plane_normal;
} ShatterBurstVars;

typedef struct {
    vu0_q position;
    vu0_q f10;
    vu0_q plane_normal;
    f32 f30;
    f32 piece_speed;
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
} ShatterExplosionDesc;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x98 - 0x20];
    s32 f98;
    u8 pad9C[0x10];
    ShatterBurstVars *vars;
} ShatterMoby;

extern void moby_copy_placement(ShatterMoby *, s32);
extern void vector_random_speed(vu0_q *, f32, f32);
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
void shatter_burst_start(ShatterMoby *moby, ShatterExplosionDesc *settings, vu0_q *normal, s32 count) {
    ShatterBurstVars *vars = moby->vars;
    s32 i;

    moby_copy_placement(moby, 0);
    moby->position = settings->position;
    vars->has_plane_normal = 0;
    if (normal != 0) {
        vars->plane_normal = *normal;
        vars->has_plane_normal = 1;
    } else {
        vars->plane_normal = settings->plane_normal;
    }
    vars->f1A = 0;
    vars->f19 = count;
    vars->piece_count = count;
    for (i = 0; i < vars->piece_count; i++) {
        ShatterPiece *part = (ShatterPiece *)((u8 *)vars + i * 0x30);

        part->active = 1;
        part->position = moby->position;
        part->f78 = 0;
        vector_random_speed(&part->velocity, settings->piece_speed * 0.6f, settings->piece_speed);
        if (vu0_read_x(dot(part->velocity, vars->plane_normal)) < 0.0f) {
            part->velocity = vu0_scale_xyz(part->velocity, vu0_lit_x(-1.0f));
        }
        vu0_store_x(&part->speed, length(part->velocity));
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
        vars->f30 = settings->piece_speed * 1.6f;
    } else {
        vars->f30 = settings->f74;
    }
    moby->f98 = 0;
}
