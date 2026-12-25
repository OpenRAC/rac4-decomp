/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_05.h"
#include "names/pal/levels.h"

typedef struct Moby {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x30 - 0x24];
    u8 update_dist;
    u8 f31;
    s16 draw_dist;
    u16 flags;
    u8 pad36[2];
    u64 color;
    u8 pad40[0x70 - 0x40];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    struct Bolt *vars;
    u8 padB0[0xC0 - 0xB0];
    vu0_q basis[3];
    f32 angle[4];
} Moby;

typedef struct Bolt {
    vu0_q velocity;
    Moby *owner;
    f32 damage;
    u8 pad18[0x20 - 0x18];
    f32 radius;
    s32 age;
    u8 pad28[4];
    s32 damage_flags;
    s32 shooter;
    u8 f34;
    u8 pad35[3];
    f32 back;
    f32 front;
    s32 colors[3];
    s32 kind;
} Bolt;

typedef struct {
    s32 rgba;
} Color;

extern Moby *func_0046C1F0(s32, s32);
extern f32 func_00454208(f32, f32);
extern f32 func_00454328(f32, f32);
extern f32 func_00472EB8(f32, f32);
extern void func_00493E80(vu0_q *, s32, f32, f32, s32, s32, s32, vu0_q, f32, s32);
extern void func_004E2EF0(s32, s32, Moby *);
extern s32 D_0021EE54;
extern s32 zero_vector[2];
Color D_L05_00220FD0 = {0x4096200A};
Color D_L05_00220FD4 = {0x96200A};
Color D_L05_00220FD8 = {0x8000004F};
Color D_L05_00220FDC = {0x4F};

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


static __inline__ f32 length_xyz(vu0_q v) {
    vu0_q saved[2];
    s32 acc;
    vu0_q root = vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved);
    return vu0_read_x(root);
}

static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];
    vu0_q root = vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved);
    return vu0_read_x(root);
}

/* Spawns an energy bolt that flies along its velocity, with a flash of its colour. */
Moby *energy_bolt_spawn(Moby *owner, f32 damage, vu0_q *velocity, vu0_q *position, s32 damage_flags, s32 shooter, s32 flag, s32 kind) {
    Moby *moby;
    Bolt *bolt;
    f32 size, front, drag;
    s32 life = 10;

    moby = func_0046C1F0(0xEA7, 0x80);
    if (moby != 0) {
        moby->update_dist = 0xFF;
        moby->draw_dist = 0xFF;
        moby->f31 = 1;
        moby->state = 0;
        bolt = moby->vars;
        moby->color = owner->color;
        moby->position = *position;
        bolt->velocity = *velocity;
        bolt->owner = owner;
        bolt->damage = damage;
        bolt->radius = 0.15f;
        moby->flags |= 0x208;
        bolt->damage_flags = damage_flags;
        bolt->shooter = shooter;
        bolt->f34 = flag;
        front = length_xyz(*velocity) * 0.8f;
        bolt->front = front;
        bolt->back = -front;
        moby->angle[2] = func_00454328(func_00454208(vec_x(*velocity), vec_y(*velocity)), 1.5707964f);
        moby->angle[0] = -func_00454208(length_xy(*velocity), vu0_lane_z(*velocity));
        euler_basis(moby, moby->angle);
        moby->flags |= 0x100;
        moby->alpha = 0x80;
        moby->scale = 0.0725f;
        bolt->age = 0;
        size = func_00472EB8(1.5f, 3.0f);
        if (D_0021EE54 == 1) {
            switch (kind) {
            case 1:
            case -1:
                bolt->colors[0] = D_L05_00220FD8.rgba;
                bolt->colors[1] = D_L05_00220FDC.rgba;
                bolt->colors[2] = D_L05_00220FD8.rgba;
                break;
            case 0:
            default:
                bolt->colors[0] = D_L05_00220FD0.rgba;
                bolt->colors[1] = D_L05_00220FD4.rgba;
                bolt->colors[2] = 0x80803010;
                break;
            }
        } else {
            if (kind == -1) {
                bolt->colors[0] = D_L05_00220FD8.rgba;
                bolt->colors[1] = D_L05_00220FDC.rgba;
                bolt->colors[2] = D_L05_00220FD8.rgba;
            } else {
                bolt->colors[0] = D_L05_00220FD0.rgba;
                bolt->colors[1] = D_L05_00220FD4.rgba;
                bolt->colors[2] = 0x80803010;
            }
        }
        bolt->kind = kind;
        drag = 0.0f;
        func_00493E80(&moby->position, 0xC, size * 0.3f, size, bolt->colors[2], 0, life, *(vu0_q *)zero_vector, drag, 0);
        func_00493E80(&moby->position, 0xC, size * 0.04f, size * 0.4f, -1, 1, -life, *(vu0_q *)zero_vector, drag, 0);
        func_004E2EF0(0, 0, moby);
    }
    return moby;
}
