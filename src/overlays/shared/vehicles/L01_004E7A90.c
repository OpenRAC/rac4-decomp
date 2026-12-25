/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 pad0[0x24];
    f32 f24;
} Class;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x358];
    Moby *f358;
} Vars;

struct Moby {
    vu0_q f0, f10;
    u8 f20;
    u8 pad21[3];
    Class *f24;
    u8 pad28[8];
    u8 f30, f31;
    u16 f32_, f34;
    u8 pad36[2];
    u64 f38;
    u8 pad40[0x30];
    f32 f70;
    u8 pad74[0xAC - 0x74];
    Vars *fAC;
    u8 padB0[8];
    Moby *fB8;
    u8 padBC[4];
    vu0_q fC0[3];
};

extern vu0_q coll_normal;
extern Moby *moby_spawn(s32, s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_update_bounds(Moby *);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern void func_L01_005A8680(Moby *, Moby *);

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

/* Stores a vector scaled to length 1. */
static __inline__ void set_unit(vu0_q *out, vu0_q v) {
    *out = unit_of(v);
}

/* The cross product of the second and third rows of a basis. */
static __inline__ vu0_q side(const vu0_q *m) {
    return cross(m[1], m[2]);
}

/* Spawns the shell that a moby drops: the same place, size and heading, laid flat on the ground below it. */
void func_L01_004E7A90(Moby *moby) {
    Vars *vars = moby->fAC;
    Moby *shell = moby_spawn(0x2070, 0);

    if (shell != NULL) {
        f32 ground;

        vars->f358 = shell;
        func_L01_005A8680(shell, moby);
        shell->f70 = shell->f24->f24 * (moby->f70 / moby->f24->f24);
        shell->f30 = moby->f30;
        shell->f34 |= 0x102;
        shell->f20 = 1;
        shell->f32_ = moby->f32_;
        shell->f31 = 1;
        shell->fB8 = moby;
        shell->f38 = moby->f38;
        ground = collision_ground_height(moby->f10, 4, moby, 0.5f, 64.0f);
        if (ground == 0.0f) {
            shell->f10 = moby->f10;
            shell->fC0[0] = moby->fC0[0];
            shell->fC0[1] = moby->fC0[1];
            shell->fC0[2] = moby->fC0[2];
        } else {
            shell->f10 = moby->f10;
            shell->f10 = vu0_set_z(shell->f10, vu0_float_x(ground));
            set_unit(&shell->fC0[2], coll_normal);
            set_unit(&shell->fC0[1], cross(shell->fC0[2], moby->fC0[0]));
            set_unit(&shell->fC0[0], side(moby->fC0));
        }
        moby_update_bounds(shell);
        moby_joint_world_position(shell, 0, &moby->f10);
    }
}
