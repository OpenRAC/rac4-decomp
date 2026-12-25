/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    f32 angle[6];
    f32 ground_height;
    s16 core_frames;
    s16 life_frames;
    f32 f20;
    f32 f24;
    s16 f28;
    s16 f2A;
    f32 f2C;
    f32 f30;
    s16 f34;
    s16 f36;
    f32 f38;
    f32 f3C;
    s32 f40;
    f32 f44;
    u8 pad48[8];
    s32 detail_level;
} Vars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[0xF];
    u8 alpha;
    u8 pad31;
    s16 range;
    u8 pad34[0x78];
    Vars *vars;
    u8 padB0[0x10];
    vu0_q axes[3];
} Moby;

typedef struct {
    f32 x, y, z, w;
} Row;

extern vu0_q cameras[];
extern Moby *func_0046C1F0(s32, s32);
extern vu0_q func_0047B5F8(vu0_q, s32);
extern f32 func_00472F70(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern s32 func_0047C6F8(vu0_q, f32, f32 *);
extern void big_blast_burst_spawn(Moby *, vu0_q *, s32);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r = v;

    vu0_normalize(&r);
    return r;
}

/* The cross product of two vectors. */
static __inline__ vu0_q cross(vu0_q a, vu0_q b) {
    return vu0_cross_xyz(b, a, b);
}

/* A vector with W set to 1. */
static __inline__ vu0_q as_point(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Three axes from a front and an up direction. */
static __inline__ void look(vu0_q *axes, vu0_q front, vu0_q up) {
    vu0_q side = unit_of(cross(up, front));

    axes[0] = front;
    axes[1] = side;
    axes[2] = cross(front, side);
}

static __inline__ s32 far_below(vu0_q position, f32 ground) {
    s32 r = 1;

    if (!(vec_z(position) - ground >= 6.0f)) {
        r = 0;
    }
    return r;
}

/* Spawns a large blast moby (class 0xD4E) at a point facing a direction, sets its timers
   according to visibility and fires the opening burst. Returns the moby. */
Moby *big_blast_spawn(s32 unused, vu0_q position, vu0_q direction, s32 detail_level, s32 flash, f32 ground_height) {
    Moby *moby = func_0046C1F0(0xD4E, 0x80);

    if (moby != 0) {
        Vars *pvars = moby->vars;
        vu0_q up;

        moby->alpha = 0xFF;
        moby->range = 0xFF;
        moby->f20 = 0;
        moby->position = as_point(position);
        up = func_0047B5F8(moby->position, 1);
        vu0_normalize(&direction);
        look(moby->axes, direction, up);
        ((Row *)moby->axes)[0].w = 0.0f;
        ((Row *)moby->axes)[1].w = 0.0f;
        ((Row *)moby->axes)[2].w = 0.0f;
        pvars->detail_level = detail_level;
        moby->position = vu0_add_xyz(moby->position, vu0_scale_xyz(moby->axes[0], vu0_const_x(0x3F000000)));
        if (ground_height != 0.0f && (u8)far_below(moby->position, ground_height)) {
            ground_height = 0.0f;
        }
        pvars->ground_height = ground_height;
        pvars->angle[0] = func_00472F70();
        pvars->angle[1] = func_00472F70();
        pvars->angle[2] = func_00472F70();
        pvars->angle[3] = func_00472F70();
        pvars->angle[4] = func_00472F70();
        pvars->angle[5] = func_00472F70();
        pvars->core_frames = 17;
        pvars->life_frames = 50;
        pvars->f20 = 0.05882353f;
        pvars->f24 = 0.02f;
        pvars->f28 = 15;
        pvars->f2C = 0.06666667f;
        pvars->f2A = 33;
        pvars->f30 = 0.030303031f;
        if (coll_test_line(&moby->position, cameras, 0x1002, 0, 0)) {
            pvars->f36 = 0;
        } else {
            pvars->f36 = 13;
            pvars->f38 = 0.07692308f;
            if (func_0047C6F8(as_point(moby->position), 128.0f, 0) == 1) {
                pvars->f34 = flash != 0 ? 3 : 0;
                pvars->f3C = 1.0f / (f32)pvars->f34;
                pvars->f40 = 13;
                pvars->f44 = 0.083333336f;
            } else {
                pvars->f34 = 0;
                pvars->f40 = 0;
            }
        }
        big_blast_burst_spawn(moby, &up, detail_level);
    }
    return moby;
}
