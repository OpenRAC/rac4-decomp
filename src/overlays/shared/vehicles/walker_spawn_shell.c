/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct Moby Moby;

typedef struct {
    u8 pad0[0x358];
    Moby *f358;
} Vars;

struct Moby {
    vu0_q bounding_sphere, position;
    u8 state;
    u8 pad21[3];
    Class *class_data;
    u8 pad28[8];
    u8 f30, f31;
    u16 f32_, mode_flags;
    u8 pad36[2];
    u64 light_word;
    u8 pad40[0x30];
    f32 scale;
    u8 pad74[0xAC - 0x74];
    Vars *pvars;
    u8 padB0[8];
    Moby *parent;
    u8 padBC[4];
    vu0_q basis[3];
};

extern vu0_q coll_normal;
extern Moby *moby_spawn(s32, s32);
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern void moby_update_bounds(Moby *);
extern f32 collision_ground_height(vu0_q, s32, Moby *, f32, f32);
extern void moby_copy_team_bits(Moby *, Moby *);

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
void walker_spawn_shell(Moby *moby) {
    Vars *vars = moby->pvars;
    Moby *shell = moby_spawn(0x2070, 0);

    if (shell != NULL) {
        f32 ground;

        vars->f358 = shell;
        moby_copy_team_bits(shell, moby);
        shell->scale = shell->class_data->scale * (moby->scale / moby->class_data->scale);
        shell->f30 = moby->f30;
        shell->mode_flags |= 0x102;
        shell->state = 1;
        shell->f32_ = moby->f32_;
        shell->f31 = 1;
        shell->parent = moby;
        shell->light_word = moby->light_word;
        ground = collision_ground_height(moby->position, 4, moby, 0.5f, 64.0f);
        if (ground == 0.0f) {
            shell->position = moby->position;
            shell->basis[0] = moby->basis[0];
            shell->basis[1] = moby->basis[1];
            shell->basis[2] = moby->basis[2];
        } else {
            shell->position = moby->position;
            shell->position = vu0_set_z(shell->position, vu0_float_x(ground));
            set_unit(&shell->basis[2], coll_normal);
            set_unit(&shell->basis[1], cross(shell->basis[2], moby->basis[0]));
            set_unit(&shell->basis[0], side(moby->basis));
        }
        moby_update_bounds(shell);
        moby_joint_world_position(shell, 0, &moby->position);
    }
}
