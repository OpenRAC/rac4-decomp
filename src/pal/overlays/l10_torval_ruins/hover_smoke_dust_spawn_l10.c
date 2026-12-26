/* cflags: @divpad -G16 -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_10.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xA0];
    vu0_q basis[3];
} Moby;

/* Number, spread and speed, colours and times (shortest, longest) of the smoke, then the same of the dust. */
s32 hover_smoke_puff_count = 6;
f32 hover_smoke_spread_radius = 0.1f;
f32 hover_smoke_drift_speed_max = 0.060000002f;
f32 hover_smoke_sink_speed_min = 0.10000001f;
f32 hover_smoke_sink_speed_max = 0.24000001f;
f32 hover_smoke_drag_factor = 0.6f;
f32 hover_smoke_velocity_size_base = 2.0f;
f32 hover_smoke_drag_size_base = 1.0f;
f32 hover_smoke_size_jitter = 0.3f;
s32 hover_smoke_color_low = 0x8060FFFF;
s32 hover_smoke_color_high = 0x806080FF;
s32 hover_smoke_second_color = 0x606060;
s32 hover_smoke_lifetime_minimums[3] = { 1, 2, 1 };
s32 hover_smoke_lifetime_maximums[3] = { 1, 8, 15 };
s32 hover_smoke_texture_id = 0x17;
s32 hover_smoke_flag_chance = 6;
s32 hover_dust_max_count = 8;
f32 hover_dust_max_height = 50.0f;
f32 hover_dust_speed_min = 0.060000002f;
f32 hover_dust_speed_max = 0.24000001f;
f32 hover_dust_drag_factor = 1.0f;
f32 hover_dust_rise_per_frame = 0.00040000002f;
f32 hover_dust_start_size_max = 2.0f;
f32 hover_dust_end_size_max = 3.0f;
f32 hover_dust_size_jitter = 0.1f;
s32 hover_dust_color = 0x80505860;
s32 hover_dust_second_color = 0xA0C0C0;
s32 hover_dust_lifetime_minimums[3] = { 5, 60, 10 };
s32 hover_dust_lifetime_maximums[3] = { 10, 60, 15 };
s32 hover_dust_texture_id = 0x17;

extern f32 rand_angle_pal(void);
extern f32 rand_range_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern s32 rand_below_pal(s32);
extern s32 color_mix_pal(s32, s32, f32);
extern s32 lerp_int(s32, s32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern s32 particle_spawn_type2(vu0_q *, vu0_q *, vu0_q *, u32, u32, s32, s32, s32, s32);

/* A number of 60 Hz frames in 50 Hz frames. */
static __inline__ f32 frames_50(f32 n) {
    return (n * 5.0f + 2.0f) / 6.0f;
}

static __inline__ vu0_q pack(vu0_q xy, vu0_q zw) {
    return vu0_join(xy, zw);
}

static __inline__ void flat_direction(vu0_q *v, f32 angle, f32 length) {
    f32 heading[2];
    vu0_q lanes;
    s32 vf15;

    lanes = vu0_call_c60(angle, vf15);
    heading[0] = vec_x(lanes);
    heading[1] = vec_x(__builtin_prot3w(lanes));
    *v = vu0_set_xyz(*v, vu0_join(vu0_quad_floats(heading[1] * length, heading[0] * length), vu0_pair_const_q(0, 0)));
}

static __inline__ void turn(vu0_q *v, const vu0_q *basis) {
    *v = vu0_turn_xyz(*v, basis);
}

static __inline__ void set_height(vu0_q *v, f32 height) {
    *v = vu0_set_z(*v, vu0_float_x(height));
}

static __inline__ void set_time(vu0_q *v, f32 time) {
    *v = vu0_set_w(*v, vu0_w_float(time));
}

static __inline__ void scale(vu0_q *out, const vu0_q *v, vu0_q by) {
    *out = vu0_scale_xyz(*v, by);
}

/* Smoke below a hovering moby, spread over a disc in its own frame, and dust on the ground under it, which gets thicker and
 * faster the closer the moby is to it. height is that of the ground. */
void hover_smoke_dust_spawn_l10(Moby *moby, f32 height) {
    vu0_q position;
    vu0_q velocity;
    vu0_q drag;
    vu0_q place;
    vu0_q drift;
    vu0_q slowing;
    vu0_q smoke_origin;
    vu0_q ground;
    f32 strength;
    s32 count;
    s32 i, j;

    smoke_origin = vu0_add_xyz(vu0_turn_xyz(pack(vu0_xy_const(0, 0), vu0_z_const(0xBF800000)), moby->basis), moby->position);
    ground = vu0_set_z(smoke_origin, vu0_float_x(height));
    for (j = 0; j < hover_smoke_puff_count; j++) {
        s32 rise = (rand_int_pal(hover_smoke_lifetime_minimums[0], hover_smoke_lifetime_maximums[0]) * 5 + 2) / 6;
        s32 stay = (rand_int_pal(hover_smoke_lifetime_minimums[1], hover_smoke_lifetime_maximums[1]) * 5 + 2) / 6;
        s32 fall = (rand_int_pal(hover_smoke_lifetime_minimums[2], hover_smoke_lifetime_maximums[2]) * 5 + 2) / 6;
        s32 color;
        f32 angle;

        rise += 5;
        stay += 20;
        fall += 40;
        angle = rand_angle_pal();
        flat_direction(&position, angle, rand_range_pal(0.0f, hover_smoke_spread_radius));
        position = vu0_add_xyz(position, smoke_origin);
        angle = rand_angle_pal();
        flat_direction(&velocity, angle, rand_range_pal(0.0f, hover_smoke_drift_speed_max));
        set_height(&velocity, -rand_range_pal(hover_smoke_sink_speed_min, hover_smoke_sink_speed_max));
        set_time(&velocity, hover_smoke_velocity_size_base + rand_range_pal(0.0f, hover_smoke_size_jitter));
        scale(&drag, &velocity, vu0_load_x(hover_smoke_drag_factor));
        set_time(&drag, hover_smoke_drag_size_base + rand_range_pal(0.0f, hover_smoke_size_jitter));
        color = color_mix_pal(hover_smoke_color_low, hover_smoke_color_high, rand_range_pal(0.0f, 1.0f));
        particle_spawn_type2(&position, &velocity, &drag, color, hover_smoke_second_color, rise, stay, fall,
                          rand_below_pal(hover_smoke_flag_chance) == 0 ? hover_smoke_texture_id | 0x10000 : hover_smoke_texture_id);
    }
    strength = (hover_dust_max_height - fabs_asm(vu0_lane_z(smoke_origin) - vu0_lane_z(ground))) / hover_dust_max_height;
    count = lerp_int(0, hover_dust_max_count, strength);
    if (strength > 0.0f && strength < 1.0f) {
        for (i = 0; i < count; i++) {
            vu0_q *at, *way, *slow;
            f32 angle, speed, size;
            s32 rise, stay, fall;

            rise = (rand_int_pal(hover_dust_lifetime_minimums[0], hover_dust_lifetime_maximums[0]) * 5 + 2) / 6;
            stay = (s32)(frames_50(rand_range_pal(hover_dust_lifetime_minimums[1], hover_dust_lifetime_maximums[1])) * strength) + 1;
            fall = (rand_int_pal(hover_dust_lifetime_minimums[2], hover_dust_lifetime_maximums[2]) * 5 + 2) / 6;
            at = &place;
            way = &drift;
            place = ground;
            angle = rand_angle_pal();
            speed = lerp_float_pal(hover_dust_speed_min, hover_dust_speed_max, strength + rand_range_pal(-0.1f, 0.1f));
            flat_direction(&drift, angle, speed);
            turn(&drift, moby->basis);
            size = lerp_float_pal(0.0f, hover_dust_start_size_max, strength);
            size += rand_range_pal(0.0f, hover_dust_size_jitter);
            set_time(&drift, size);
            slow = &slowing;
            scale(slow, &drift, vu0_load_x(hover_dust_drag_factor));
            slowing = vu0_add_z(slowing, vu0_float_x(hover_dust_rise_per_frame * (rise + stay + fall)));
            turn(&slowing, moby->basis);
            size = lerp_float_pal(0.0f, hover_dust_end_size_max, strength);
            size += rand_range_pal(0.0f, hover_dust_size_jitter);
            set_time(&slowing, size);
            particle_spawn_type2(at, way, slow, hover_dust_color, hover_dust_second_color, rise, stay, fall, hover_dust_texture_id);
        }
    }
}
