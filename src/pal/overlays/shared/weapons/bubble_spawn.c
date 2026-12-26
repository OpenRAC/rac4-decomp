/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

struct Moby;

typedef struct Angle {
    f32 x;
    f32 y;
    f32 z;
    s32 w;
} Angle;

typedef struct BubbleVars {
    u8 pad00[0x44];
    s16 lifetime;
    s16 f46;
    s32 f48;
    f32 radius;
    u8 pad50[0x60 - 0x50];
    f32 damage;
    s32 f64_;
    s32 kind;
    struct Owner *owner;
    vu0_q velocity;
    vu0_q drift;
} BubbleVars;

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x23 - 0x20];
    u8 alpha;
    u8 pad24[0x30 - 0x24];
    u8 f30;
    u8 f31;
    s16 f32_;
    u8 pad34[0x60 - 0x34];
    s32 color;
    u8 pad64[0x70 - 0x64];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    BubbleVars *vars;
    u8 padB0[0xB8 - 0xB0];
    struct Moby *parent;
    u8 padBC[0xC0 - 0xBC];
    vu0_q basis[3];
    Angle angle;
} Moby;

typedef struct Owner {
    u8 pad0000[0x2EF0];
    Moby *moby;
} Owner;

Moby *moby_spawn_pal(s32, s32);
void func_00474368(void *, s32, s32);
void moby_set_rgb_packed(void *, s32);
s32 tracked_moby_add(void *);
f32 rand_range_pal(f32, f32);
void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
void func_00421C48(void *);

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

static __inline__ void set_angle(Angle *angle, f32 x, f32 y, f32 z) {
    angle->x = x;
    angle->y = y;
    angle->z = z;
    angle->w = 0;
}

/* The root of a sum, left in the register of the squares it was added up from. */

static __inline__ vu0_q distance(vu0_q from, vu0_q to) {
    vu0_q saved[2];
    vu0_q product = vu0_square(vu0_sub_xyz(to, from));

    saved[1] = vu0_sqrt_slot_into(vu0_sum_xyz(product, vu0_ones()), saved, product);
    return saved[1];
}

/* Spawns a bubble projectile of class 0x20E3 at a point with a velocity, a drift direction and a
   random turn. Returns it, or 0. */
Moby *bubble_spawn(Owner *owner, vu0_q position, vu0_q velocity, vu0_q drift, s32 kind, s32 lifetime, f32 scale, f32 damage) {
    Moby *moby = moby_spawn_pal(0x20E3, 0xA0);
    BubbleVars *vars;
    vu0_q joint_point;

    if (moby == 0) {
        return 0;
    }
    moby->f30 = 0xFF;
    moby->f32_ = 0x80;
    moby->alpha = 0x70;
    moby->f31 = 1;
    moby->color = 0x70506070;
    vars = moby->vars;
    moby->parent = owner->moby;
    func_00474368(moby, 0, -1);
    moby_set_rgb_packed(moby, moby->color);
    moby->position = position;
    vars->damage = damage;
    vars->velocity = velocity;
    vars->drift = drift;
    vars->kind = kind;
    vars->owner = owner;
    vars->f64_ = tracked_moby_add(moby);
    moby->scale *= scale;
    set_angle(&moby->angle, rand_range_pal(-3.1415927f, 3.1415927f),
              rand_range_pal(-3.1415927f, 3.1415927f), rand_range_pal(-3.1415927f, 3.1415927f));
    euler_basis(moby, &moby->angle.x);
    moby_joint_world_position_pal(moby, 0, &joint_point);
    vu0_store_x(&vars->radius, distance(moby->position, joint_point));
    vars->lifetime = (lifetime * 5 + 2) / 6;
    vars->f46 = 0;
    func_00421C48(vars);
    return moby;
}
