/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 pad00[0x24];
    f32 f24;
} Class;

typedef struct Moby Moby;

typedef struct {
    u8 pad000[0x274];
    Moby *ground_base;
} TurretVars;

struct Moby {
    u8 pad00[0x10];
    vu0_q f10;
    u8 f20;
    u8 pad21[3];
    Class *f24;
    u8 pad28[8];
    u8 f30;
    u8 f31;
    u16 f32;
    u16 f34;
    u8 pad36[2];
    u64 f38;
    u8 pad40[0x30];
    f32 f70;
    u8 pad74[0x38];
    TurretVars *fAC;
    u8 padB0[8];
    Moby *fB8;
    u8 padBC[4];
    vu0_q fC0[3];
};

extern vu0_q coll_normal;

extern Moby *moby_spawn(s32, s32);
extern f32 collision_ground_height(vu0_q, f32, f32, s32, Moby *);
extern void moby_update_bounds(Moby *);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The unit vector at right angles to two others. */
static __inline__ void unit_cross(vu0_q *out, vu0_q a, vu0_q b) {
    *out = unit_of(vu0_cross_xyz(b, a, b));
}

static __inline__ void unit_copy(vu0_q *out, vu0_q v) {
    *out = unit_of(v);
}

/* The first row of a basis from the other two of another one. */
static __inline__ void set_first(vu0_q *out, const vu0_q *basis) {
    unit_cross(out, basis[1], basis[2]);
}

/* Creates the object that stands on the ground below another one, turned like it, and keeps it in the other's record. */
void func_L01_004FB978(Moby *moby) {
    TurretVars *vars = moby->fAC;
    Moby *base = moby_spawn(0x2738, 0);

    if (base != 0) {
        f32 height;

        vars->ground_base = base;
        base->f70 = base->f24->f24 * (moby->f70 / moby->f24->f24);
        base->f30 = moby->f30;
        base->f34 |= 0x102;
        base->f20 = 1;
        base->f32 = moby->f32;
        base->f31 = 1;
        base->fB8 = moby;
        base->f38 = moby->f38;
        height = collision_ground_height(moby->f10, 0.5f, 64.0f, 4, moby);
        if (height == 0.0f) {
            base->f10 = moby->f10;
            base->fC0[0] = moby->fC0[0];
            base->fC0[1] = moby->fC0[1];
            base->fC0[2] = moby->fC0[2];
        } else {
            base->f10 = moby->f10;
            base->f10 = vu0_set_z(base->f10, vu0_float_x(height));
            unit_copy(&base->fC0[2], coll_normal);
            unit_cross(&base->fC0[1], base->fC0[2], moby->fC0[0]);
            set_first(&base->fC0[0], moby->fC0);
        }
        moby_update_bounds(base);
        moby_joint_world_position(base, 0, &moby->f10);
    }
}
