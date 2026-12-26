/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x289];
    u8 x289;
    u8 pad28A[0x4DC - 0x28A];
    f32 shot_speed;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *vars;
    u8 padB0[0xF8 - 0xB0];
    f32 yaw;
} Moby;

extern s32 D_002239D0[2];
extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern f32 rand_range(f32, f32);
extern f32 angle_add(f32, f32);
extern vu0_q vector_from_angles(s32 *, f32, f32, f32);
extern void combat_bot_shot_spawn(Moby *, vu0_q, vu0_q, s32, f32, f32, f32);


/* The point halfway between two points. */
static __inline__ vu0_q middle_of(vu0_q to, vu0_q from) {
    vu0_q half = vu0_const_x(0x3F000000);

    return vu0_scale_xyz(vu0_add_xyz(from, to), half);
}

/* Launches a shot from the middle of two joints along a jittered heading. */
void combat_bot_fire_shot(Moby *m) {
    Vars *v = m->vars;
    vu0_q a;
    vu0_q b;
    vu0_q mid;
    vu0_q vel;
    f32 yaw, pitch, r;

    moby_joint_world_position(m, 0xF, &a);
    moby_joint_world_position(m, 0x10, &b);
    mid = middle_of(b, a);
    yaw = angle_add(m->yaw, rand_range(-0.34906584f, 0.34906584f));
    pitch = rand_range(0.13962634f, 0.2617994f);
    vel = vector_from_angles(D_002239D0, v->shot_speed, yaw, pitch);
    r = rand_range(0.5f, 1.0f);
    combat_bot_shot_spawn(m, mid, vel, 0, r, r * 2.7f, v->x289);
}
