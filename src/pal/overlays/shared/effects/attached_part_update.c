/* cflags: @divpad -ffast-math -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q velocity;
    vu0_q spin;
    f32 floor;
    s32 bounces;
    s32 f28;
    f32 size;
} AttachedPartVars;

typedef struct {
    f32 x, y, z, w;
} Vec4;

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[2];
    u8 alpha;
    u8 pad24[0x10];
    u16 flags;
    u8 pad36[0x34];
    u16 age;
    u8 pad6C[4];
    f32 scale;
    u8 pad74[0x38];
    AttachedPartVars *vars;
    u8 padB0[8];
    struct Moby *target;
    u8 padBC[2];
    u8 fBE;
    u8 padBF[0x31];
    Vec4 rotation;
} Moby;

typedef struct {
    u8 pad0[4];
    s32 flags;
    u8 pad8[0x118];
    vu0_q velocity;
} Mover;

extern f32 lerp_float_pal(f32, f32, f32);
extern s32 lerp_int(s32, s32, f32);
extern Mover *moby_get_motion_vars_pal(Moby *);
extern f32 moby_get_time_scale(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern s32 sound_play_moby_pal(s32, s32, Moby *);
extern void moby_delete_pal(Moby *);
extern f32 rand_angle_pal(void);
extern f32 rand_range_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);

static __inline__ void resize(vu0_q *v, f32 length) {
    *v = vu0_resize_copy(*v, length);
}

static __inline__ void set_z(vu0_q *v, vu0_q z) {
    *v = vu0_set_z(*v, z);
}

static __inline__ vu0_q copy_xyz(vu0_q d, vu0_q s) {
    __asm__("vmove.xyz %0, %1" : "+j"(d) : "j"(s));
    return d;
}

static __inline__ s32 below(f32 a, f32 b) {
    s32 r = a < b;
    return (u8)r;
}

static __inline__ s32 first_time(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* A part fixed to another moby: grows in over 8 frames and moves with it, is thrown off when that one is gone or lets it go,
 * then falls, bounces twice and fades out. */
void attached_part_update(Moby *moby) {
    AttachedPartVars *vars = moby->vars;

    switch (moby->state) {
    case 0:
        if (moby->age < 9) {
            f32 t = moby->age / 8.0f;

            t = t < 1.0f ? t : 1.0f;
            t = t > 0.0f ? t : 0.0f;
            moby->scale = lerp_float_pal(vars->size * 0.5f, vars->size, t);
            moby->alpha = lerp_int(0x10, 0x40, t);
        }
        if (moby->target == 0 || moby->target->state == 0xFE || moby->target->state == 0xFD || moby_get_motion_vars_pal(moby->target) == 0 ||
            (moby_get_motion_vars_pal(moby->target)->flags & 0x100)) {
            f32 x, y, z;

            vars->velocity = vu0_sub_xyz(moby->position, moby->target->position);
            resize(&vars->velocity, rand_range_pal(6.0f, 12.0f) * 0.020000001f);
            set_z(&vars->velocity, vu0_float_x(rand_range_pal(4.0f, 10.0f) * 0.020000001f));
            x = rand_angle_pal();
            y = rand_angle_pal();
            z = rand_angle_pal();
            vars->spin = copy_xyz(vars->spin, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
            vars->spin = vu0_scale_xyz(vars->spin, vu0_const_x(0x3D23D70A));
            func_00474368(moby, 1, -1);
        } else if (moby_get_time_scale(moby->target) > 0.0f || (moby->target->flags & 1)) {
            f32 x, y, z;

            vars->velocity = vu0_sub_xyz(moby->position, moby->target->position);
            resize(&vars->velocity, rand_range_pal(1.0f, 5.0f) * 0.020000001f);
            set_z(&vars->velocity, vu0_const_x(0));
            x = rand_angle_pal();
            y = rand_angle_pal();
            z = rand_angle_pal();
            vars->spin = copy_xyz(vars->spin, vu0_join(vu0_quad_floats(x, y), vu0_z_and_zero(z)));
            vars->spin = vu0_scale_xyz(vars->spin, vu0_const_x(0x3CA3D70A));
            func_00474368(moby, 1, -1);
        } else {
            Mover *mover = moby_get_motion_vars_pal(moby->target);

            if (mover != 0) moby->position = vu0_add_xyz(moby->position, mover->velocity);
        }
        break;
    case 1:
        if (first_time(moby)) {
            sound_play_moby_pal(0, 0, moby);
            moby->alpha = 0x40;
            moby->scale = vars->size;
        }
        vars->velocity = vu0_add_z(vars->velocity, vu0_const_x(0xBC03126F));
        moby->position = vu0_add_xyz(moby->position, vars->velocity);
        moby->rotation.x = angle_add_pal(vu0_lane_x(vars->spin), moby->rotation.x);
        moby->rotation.y = angle_add_pal(vu0_lane_y(vars->spin), moby->rotation.y);
        moby->rotation.z = angle_add_pal(vu0_lane_z(vars->spin), moby->rotation.z);
        if (below(((Vec4 *)&moby->position)->z, vars->floor)) {
            set_z(&vars->velocity, vu0_float_x(vec_z(vars->velocity) * -0.5f));
            vars->bounces++;
        }
        if (vars->bounces >= 2) {
            moby->alpha--;
            if (moby->alpha < 2) func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        moby_delete_pal(moby);
        break;
    }
    moby->age++;
}
