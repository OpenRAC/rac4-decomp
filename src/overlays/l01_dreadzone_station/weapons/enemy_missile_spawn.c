/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

typedef struct {
    vu0_q dir;
    vu0_q start;
    s32 mode;
    u8 pad24[0x8];
    s32 target;
    u8 pad30[0x40];
    s32 f70;
    u8 pad74[0x8];
    s32 f7C;
    vu0_q f80;
} EnemyMissileVars;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x4];
    Class *cls;
    u8 pad28[0x48];
    f32 scale;
    u8 pad74[0x38];
    EnemyMissileVars *vars;
    u8 padB0[0x44];
    f32 pitch;
    f32 yaw;
} Moby;

extern Moby *moby_spawn(s32 classId, s32 size);
extern void moby_copy_placement(void *obj, void *source);
extern void func_00476C38(void *obj);
extern f32 rand_range_signed(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 math_atan2(f32 x, f32 y);
extern s32 rand_below(s32);

static inline f32 flat_length(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

/* Spawns a class 0x1D85 missile at pos with velocity dir, its z turned by a random angle, aimed along it;
 * one in 30 gets mode 1, the rest -1. Returns it, or 0 if none was free.
 * The do/while (0) round the store of the mode is needed: it ends the scheduler's block, else the 0.4f is loaded before the class. */
Moby *enemy_missile_spawn(void *parent, vu0_q pos, vu0_q dir, s32 target, s32 a4, s32 a5) {
    Moby *moby;
    EnemyMissileVars *vars;
    f32 z;
    s32 mode;
    vu0_q k;

    moby = moby_spawn(0x1D85, 0x90);
    if (moby != 0) {
        moby_copy_placement(moby, parent);
        moby->position = pos;
        func_00476C38(moby);
        vars = moby->vars;
        z = vu0_quad_z(dir);
        vars->dir = dir;
        vars->start = dir;
        z = angle_add(z, rand_range_signed(2.0f, 25.0f) * 0.017453292f);
        k = vu0_float_x(z);
        vars->dir = vu0_set_z(vars->dir, k);
        moby->pitch = -math_atan2(flat_length(dir), vec_z(dir));
        moby->yaw = math_atan2(vec_x(dir), vec_y(dir));
        vars->f80 = vu0_set_x(vars->f80, vu0_const_x(0));
        vars->f80 = vu0_set_y(vars->f80, vu0_const_x(0));
        vars->f80 = vu0_set_z(vars->f80, vu0_const_x(0));
        vars->target = target;
        vars->f70 = a4;
        vars->f7C = a5;
        if (rand_below(30) != 0) {
            rand_below(2);
            mode = -1;
        } else {
            mode = 1;
        }
        do { vars->mode = mode; } while (0);
        moby->scale = moby->cls->scale * 0.4f;
    }
    return moby;
}
