/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x1C4];
    f32 ground_height;
} Vars;

typedef struct {
    u8 pad0[0xAC];
    Vars *pvars;
} Moby;

s32 squad_bot_dust_rise_frames_min = 5;
extern s32 squad_bot_dust_stay_frames_min[2];
extern s32 squad_bot_dust_fall_frames_min[2];
s32 squad_bot_dust_rise_frames_max = 10;
extern s32 squad_bot_dust_stay_frames_max[2];
extern s32 squad_bot_dust_fall_frames_max[2];

extern void moby_joint_world_position(Moby *, s32, vu0_q *);
extern s32 lerp_int(s32, s32, f32);
extern s32 rand_int(s32, s32);
extern f32 rand_range(f32, f32);
extern f32 rand_angle(void);
extern f32 lerp_float(f32, f32, f32);
extern void particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

static __inline__ f32 height_of(const vu0_q *v) {
    return vu0_lane_z(*v);
}

/* Dust on the ground under an object that hovers within three units of it; the closer it is, the more and the faster.
 * velocity is read before it is set, as on the disc: only its w is left, and that is set next. */
void squad_bot_spawn_hover_dust(Moby *moby) {
    Vars *vars = moby->pvars;
    vu0_q joint;
    vu0_q ground;
    f32 strength;
    s32 count;
    s32 i;

    moby_joint_world_position(moby, 6, &joint);
    ground = joint;
    ground = vu0_set_z(ground, vu0_load_x(vars->ground_height));
    strength = (3.0f - fabs_asm(vec_z(joint) - height_of(&ground))) / 3.0f * 0.5f;
    count = lerp_int(0, 8, strength);
    if (strength > 0.0f && strength < 1.0f) {
        for (i = 0; i < count; i++) {
            f32 heading[2];
            vu0_q position;
            vu0_q velocity;
            vu0_q drag;
            vu0_q *at = &position;
            vu0_q *way = &velocity;
            vu0_q *slowing = &drag;
            vu0_q lanes;
            f32 angle;
            f32 speed;
            f32 size;
            s32 rise;
            s32 stay;
            s32 fall;
            s32 vf15;

            rise = rand_int(squad_bot_dust_rise_frames_min, squad_bot_dust_rise_frames_max);
            stay = (s32)(rand_range(squad_bot_dust_stay_frames_min[0], squad_bot_dust_stay_frames_max[0]) * strength) + 1;
            fall = rand_int(squad_bot_dust_fall_frames_min[0], squad_bot_dust_fall_frames_max[0]);
            position = ground;
            angle = rand_angle();
            speed = lerp_float(0.008333334f, 0.06666667f, strength + rand_range(-0.1f, 0.1f));
            lanes = vu0_call_c60(angle, vf15);
            heading[0] = vec_x(lanes);
            heading[1] = vec_x(__builtin_prot3w(lanes));
            velocity = vu0_set_xyz(velocity, vu0_join(vu0_quad_floats(heading[1] * speed, heading[0] * speed), vu0_pair_const_q(0, 0)));
            size = lerp_float(0.0f, 0.2f, strength);
            size += rand_range(0.0f, 0.1f);
            velocity = vu0_set_w(velocity, vu0_w_float(size));
            drag = vu0_scale_xyz(velocity, vu0_lit_x(0.7f));
            drag = vu0_add_z(drag, vu0_float_x((rise + stay + fall) * 0.00027777777f));
            size = lerp_float(0.0f, 0.7f, strength);
            size += rand_range(0.0f, 0.1f);
            drag = vu0_set_w(drag, vu0_w_float(size));
            particle_spawn_type2(at, way, slowing, 0x80505860, 0x40A0C0C0, rise, stay, fall, 0x17);
        }
    }
}
