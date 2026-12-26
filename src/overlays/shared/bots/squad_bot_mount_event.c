/* cflags: -mvu0-use-vf0-vf4 @divpad */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct SquadBotVars SquadBotVars;

typedef struct {
    u8 pad0[0x10];
    s32 position;
} MobyView;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[4];
    MobyView *class_data;
    u8 pad28[0x48 - 0x28];
    f32 anim_speed;
    u8 pad4C[0x6A - 0x4C];
    s16 state_frames;
    u8 pad6C[0x98 - 0x6C];
    s32 collision;
    u8 pad9C[0xAC - 0x9C];
    SquadBotVars *pvars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 fBE;
    u8 padBF;
    vu0_q fC0;
} Moby;

typedef struct {
    s32 kind;
    Moby *moby;
} SquadOrder;

struct SquadBotVars {
    u8 pad0[0x19C];
    s32 f19C;
    u8 pad1A0[0x200 - 0x1A0];
    vu0_q velocity;
    u8 pad210[0x67A - 0x210];
    u8 mounted;
    u8 pad67B[0x6BC - 0x67B];
    SquadOrder *order;
    u8 pad6C0[0x730 - 0x6C0];
    s32 sound_index;
};

typedef struct {
    f32 (*f0)(Moby *);
    s32 f4;
    Moby *(*get_rider)(Moby *);
    s32 (*attach_rider)(Moby *, Moby *);
} MountVtable;

extern Moby *sphere_hit_mobys[];

extern void moby_damage_queue_hit(Moby *, Moby *, s32, vu0_q, vu0_q, f32);
extern f32 math_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern MountVtable *class_vtable_get(s32, s32, s32);
extern void moby_stop_action(void *, s32, s32);
extern void sound_stop_by_index(s32, void *);
extern s32 sound_play_moby(s32, s32, void *);
extern s32 coll_test_sphere(vu0_q *, s32, void *, void *, f32);
extern void moby_motion_move(Moby *, vu0_q, f32);

/* A vector of the given length on the ground at an angle. */
static __inline__ vu0_q flat_direction(f32 angle, f32 length) {
    f32 pair[2];
    vu0_q v;
    s32 vf15;

    vu0_sin_cos(angle, pair, vf15);
    return vu0_set_xyz(v, vu0_join(vu0_quad_floats(pair[1] * length, pair[0] * length), vu0_pair_const_q(0, 0)));
}

/* The length of a vector on the ground. */
static __inline__ f32 length_xy(vu0_q v) {
    vu0_q saved[2];

    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_square(v)), saved));
}

/* The heading of the direction a quarter turn to the left of way, seen from above. */
static __inline__ f32 side_heading(vu0_q way, vu0_q up) {
    vu0_q first, second;

    vu0_cross_twice(&first, &second, up, way);
    return math_atan2(vec_x(first), vec_y(second));
}

/* Handles the messages for climbing onto a mount: starts it, checks that the mount can be reached and puts the rider beside it,
 * facing it, and hands the rider over to the mount. Returns 0 when it cannot go on. The directions are read before they are
 * set, as on the disc: only their w is left. */
s32 squad_bot_mount_event(Moby *moby, s32 message) {
    SquadBotVars *vars = moby->pvars;

    if (message == 0) {
        vars->sound_index = sound_play_moby(0xF, 4, moby);
        moby->state_frames = 0;
    } else if (message == 1) {
        MountVtable *hook;
        s32 count, i, held;
        vu0_q ahead, spot, way, up, toward;
        f32 angle, heading;

        if (vars->order == 0 || vars->order->moby == 0) {
            moby_stop_action(moby, 0xD, 0);
            return 0;
        }
        count = coll_test_sphere(&moby->position, 1, moby, 0, 2.0f);
        for (i = 0; i < count; i++) {
            Moby *hit = sphere_hit_mobys[i];

            if (hit->class_id == 0x1099) {
                moby_damage_queue_hit(hit, 0, 0x800, hit->position, 0, 1.0f);
            }
        }
        hook = class_vtable_get(vars->order->moby->class_id, 5, 0x10);
        if (hook->get_rider(vars->order->moby) != moby || (vars->order->moby->fBE & 4)) {
            moby_stop_action(moby, 0xD, 0);
            return 1;
        }
        ahead = vu0_add_xyz(moby->position, vu0_scale_xyz(moby->fC0, vu0_const_x(0x3F800000)));
        angle = math_atan2(vec_x(ahead) - vec_x(vars->order->moby->position), vec_y(ahead) - vec_y(vars->order->moby->position));
        angle = angle_add(angle, 0.052359883f);
        spot = flat_direction(angle, 1.2f);
        spot = vu0_add_xyz(spot, vars->order->moby->position);
        angle = angle_add(angle, 1.5707964f);
        up = vu0_pack(vu0_xy_zero(), vu0_zw_const(0x3F800000));
        way = flat_direction(angle, 1.0f);
        toward = vu0_sub_xyz(spot, vars->order->moby->position);
        spot = vu0_sub_xyz(spot, way);
        heading = side_heading(toward, up);
        held = vars->order->moby->collision != 0;
        vars->order->moby->collision = 0;
        moby_motion_move(moby, vu0_sub_xyz(spot, moby->position), heading);
        {
            f32 length = length_xy(vars->velocity);

            if (held) {
                vars->order->moby->collision = vars->order->moby->class_data->position;
            }
            vars->f19C = 0;
            vars->velocity = 0;
            moby->anim_speed = length / 0.07853982f;
        }
    } else if (message == 4) {
        MountVtable *hook;

        vars->sound_index = -1;
        sound_stop_by_index(0xF, moby);
        if (vars->order == 0 || vars->order->moby == 0 || vars->order->kind != 0xA) {
            return 0;
        }
        hook = class_vtable_get(vars->order->moby->class_id, 5, 0x10);
        if (hook != 0) {
            vars->mounted = hook->f0(vars->order->moby) >= 1.0f;
            hook->attach_rider(vars->order->moby, moby);
        }
    }
    return 1;
}
