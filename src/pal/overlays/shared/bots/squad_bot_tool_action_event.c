/* cflags: @divpad -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[4];
    s32 f4;
} Held;

typedef struct {
    u8 pad000[0x67A];
    u8 timed_out;
    u8 pad67B[0x33];
    s16 f6AE;
    u8 pad6B0[0xC];
    Held *held;
    u8 pad6C0[0x40];
    vu0_q target;
} Vars;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[0x8B];
    Vars *vars;
} Moby;

extern s32 game_frame_count;
extern s32 D_221280[2];
extern s32 D_00223220[2];

extern void ribbon_moby_request_spawn(void *, vu0_q *, vu0_q *, s32, s32, s32, void *, s32, s32, u32);
extern void moby_joint_world_position_pal(Moby *, s32, vu0_q *);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern void moby_stop_action(void *, s32, s32);
extern vu0_q vector_from_angles_pal(void *, f32, f32, f32);
extern s32 particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

/* The way from one point to another. */
static __inline__ vu0_q between(const vu0_q *to, const vu0_q *from) {
    return vu0_sub_xyz(*to, *from);
}

/* Sets a vector to a direction with a length. */
static __inline__ void set_heading(vu0_q *v, f32 length, f32 yaw, f32 pitch) {
    *v = vector_from_angles_pal(D_00223220, length, yaw, pitch);
}

/* Takes a step back from a point. */
static __inline__ void step_back(vu0_q *v, vu0_q step) {
    *v = vu0_sub_xyz(*v, step);
}

/* The point 17 steps before another. */
static __inline__ vu0_q behind(const vu0_q *v, const vu0_q *step) {
    return vu0_sub_xyz(*v, vu0_scale_xyz(*step, vu0_const_x(0x41880000)));
}

/* Copies a vector. */
static __inline__ void set_vec(vu0_q *out, const vu0_q *v) {
    *out = *v;
}

/* Answers the object's events: while it holds something in one state, sparks fly to it and now and then a bolt; at the end of the count it leaves the state. */
s32 squad_bot_tool_action_event(Moby *moby, s32 event) {
    Vars *vars = moby->vars;

    if (event == 0) {
        vars->timed_out = 0;
        return 1;
    }
    if (event == 1 && moby->state == 13) {
        if (vars->held != 0 && vars->held->f4 != 0) {
            vu0_q point, position, tail, at, way;
            s32 color;
            f32 speed = rand_range_pal(0.5f, 1.0f) * 0.020000001f;
            f32 yaw = rand_angle_pal();
            f32 pitch = rand_angle_pal();

            set_heading(&way, speed, yaw, pitch);
            way = vu0_set_w(way, vu0_w_bits(0x3E800000));
            moby_joint_world_position_pal(moby, 1, &point);
            tail = vu0_scale_xyz(way, vu0_const_x(0x40000000));
            tail = vu0_set_w(tail, vu0_w_bits(0x3EE66666));
            set_vec(&position, &vars->target);
            step_back(&position, vu0_resize_copy(between(&position, &point), 0.1f));
            at = behind(&position, &tail);
            color = moby->state == 13 ? 0x80204080 : 0x808080;
            particle_spawn_type2(&at, &way, &tail, color | 0x20000000, color | 0x80000000, 1, 17, 1, 0x10019);
            if ((game_frame_count & 7) == (((s32)moby >> 8) & 7)) {
                ribbon_moby_request_spawn(D_221280, &point, &position, 7, 4, 1, 0, 0, 0, color | (0x80 << 24));
            }
        }
    } else if (event == 3 && vars->f6AE <= 0) {
        moby_stop_action(moby, 6, 0);
    } else if (event == 4) {
        vars->timed_out = vars->f6AE <= 0;
    }
    return 1;
}
