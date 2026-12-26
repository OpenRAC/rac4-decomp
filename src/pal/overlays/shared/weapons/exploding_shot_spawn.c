/* cflags: -mvu0-use-vf0-vf3 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    u8 pad10[8];
    f32 scale;
} Vars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x30 - 0x20];
    u8 update_dist;
    u8 drawn;
    s16 draw_dist;
    u8 pad34[0x6A - 0x34];
    s16 life;
    u8 pad6C[0xAC - 0x6C];
    Vars *vars;
    u8 padB0[0xB8 - 0xB0];
    void *owner;
    u8 padBC[0xC0 - 0xBC];
    vu0_q basis[3];
    f32 rotation[4];
} Moby;

extern Moby *moby_spawn_pal(s32, s32);
extern f32 math_atan2_pal(f32, f32);

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

/* The length of v's x and y, through the stack. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

/* Spawns a shot moby at a point with a velocity and scale, turned to face its direction of
   travel, with a life of 150 frames. Returns it, or 0. */
Moby *exploding_shot_spawn(void *owner, vu0_q position, vu0_q velocity, f32 scale) {
    Moby *moby = moby_spawn_pal(0x24CD, 0x80);

    if (moby != 0) {
        Vars *pvars = moby->vars;

        moby->update_dist = 0xFF;
        moby->draw_dist = 0;
        moby->drawn = 0;
        moby->life = 0x96;
        moby->owner = owner;
        moby->position = position;
        pvars->velocity = velocity;
        pvars->scale = scale;
        moby->rotation[1] = -math_atan2_pal(length_xy(velocity), vec_z(velocity));
        moby->rotation[2] = math_atan2_pal(vec_x(velocity), vec_y(velocity));
        euler_basis(moby, moby->rotation);
    }
    return moby;
}
