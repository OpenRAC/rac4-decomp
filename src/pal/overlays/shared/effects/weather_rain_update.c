/* cflags: @divpad -G16 -ffast-math -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    vu0_q position;
    vu0_q f10;
    f32 forward[4];
} CameraView;

f32 weather_rain_base_drop_rate = 1.0f;
f32 weather_rain_intensity_drop_rate = 0.18f;
f32 weather_rain_center_lift = 14.0f;
f32 weather_rain_down_view_range = 10.0f;
f32 weather_rain_level_view_range = 15.0f;
f32 weather_rain_fade_start_range = 8.0f;
f32 weather_rain_ray_top_offset = 10.0f;
f32 weather_rain_ray_bottom_offset = -10.0f;
s32 weather_rain_min_splash_drops = 2;
s32 weather_rain_max_splash_drops = 4;
f32 weather_rain_splash_drop_size = 0.1f;
f32 weather_rain_ripple_start_size = 0.05f;
f32 weather_rain_ripple_end_size = 0.5f;
s32 weather_rain_splash_texture_ids[4] = {0x19, 0x5C, 0x63, 0x5C};
s32 weather_rain_splash_color = 0x605040;
s32 weather_rain_splash_alpha = 0x30;
s32 weather_rain_ripple_color = 0x808080;
s32 weather_rain_ripple_alpha = 0x50;
s32 weather_rain_splash_alpha_l05 = 0x38;
s32 weather_rain_ripple_alpha_l05 = 0x60;
f32 weather_rain_surface_height_raise = 0.5f;
s32 weather_rain_last_update_frame = 0xffffffff;
f32 weather_rain_drop_accumulator = 0;
extern s32 game_frame_count;
extern s32 current_level;
extern vu0_q weather_rain_center_direction[1];
extern CameraView D_L00_0022CAC0;
extern vu0_q collision_hit_point[];
extern u8 *particle_texture_table[];
extern s32 random_next_int(void);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_add_pal(f32, f32);
extern s32 rand_int_pal(s32, s32);
extern f32 rand_range_pal(f32, f32);
extern f32 rand_angle_pal(void);
extern s32 lerp_int(s32, s32, f32);
extern f32 lerp_float_pal(f32, f32, f32);
extern void particle_spawn_drifting_puff_pal(vu0_q *, f32, s32, s32, f32);
extern u8 *particle_spawn_size_color_blend(vu0_q *, vu0_q *, s32, s32, u32, u32, f32, f32, f32, s32);

/* The square of a vector's length. */
static __inline__ f32 length2(vu0_q v) {
    vu0_q saved[1], sum;
    s32 acc;

    sum = vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc);
    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Whether a plane is given. */
static __inline__ s32 is_set(vu0_q *plane) {
    return length2(*plane) > 0.01f;
}

/* The two parts of a length at an angle. */
static __inline__ void polar(f32 angle, f32 length, f32 *x, f32 *y) {
    f32 pair[2];
    s32 vf15;
    vu0_q lanes = vu0_call_c60(angle, vf15);

    pair[0] = vec_x(lanes);
    pair[1] = vec_x(__builtin_prot3w(lanes));
    *x = pair[1] * length;
    *y = pair[0] * length;
}

/* Whether a point lies on the far side of a plane. */
static __inline__ s32 is_behind(vu0_q *plane, vu0_q point) {
    vu0_q saved[1];
    s32 acc;

    saved[0] = vu0_sum_acc(vu0_mul(*plane, point), vu0_ones(), acc);
    return vu0_lane_w(*plane) < vu0_read_x(saved[0]) * -1024.0f;
}

/* The height of a direction. */
static __inline__ f32 height(vu0_q *v) {
    return vu0_lane_z(*v);
}

/* A vector of three floats. */
static __inline__ void make(vu0_q *v, f32 x, f32 y, f32 z) {
    *v = vu0_join(vu0_quad_xy(x, y), vu0_z_float_q(z));
}

/* Lets rain fall round the point the camera looks at: each drop that hits the ground makes a ripple and splashes. A
 * plane keeps the drops on one side of it. Only x, y and z of offset are set. */
void weather_rain_update(vu0_q plane, f32 intensity) {
    f32 heading;
    f32 tilt;
    vu0_q centre, lift;
    s32 has_plane;

    if (game_frame_count == weather_rain_last_update_frame) {
        return;
    }
    weather_rain_last_update_frame = game_frame_count;
    weather_rain_drop_accumulator += weather_rain_base_drop_rate + intensity * weather_rain_intensity_drop_rate;
    heading = math_atan2_pal(vec_x(*(vu0_q *)D_L00_0022CAC0.forward), vec_y(*(vu0_q *)D_L00_0022CAC0.forward));
    lift = vu0_scale_xyz(weather_rain_center_direction[0], vu0_load_x(weather_rain_center_lift));
    tilt = __builtin_fabsf(vu0_lane_z(*(vu0_q *)D_L00_0022CAC0.forward));
    centre = D_L00_0022CAC0.position;
    centre = vu0_add_xyz(centre, lift);
    has_plane = is_set(&plane);
    while (weather_rain_drop_accumulator > 1.0f) {
        vu0_q offset;
        f32 t, near, far, range, cone;
        vu0_q at, none, from, to, point;
        s32 kind, splashes;
        s32 inner, outer;
        s32 i;

        weather_rain_drop_accumulator -= 1.0f;
        range = rand_range_pal(0.0f, 1.0f);
        t = lerp_float_pal(range, range * range, tilt * 0.5f + 0.5f);
        far = 1.0f - t;
        near = 1.1f - t;
        if (tilt > 0.8f) {
            range = far * weather_rain_down_view_range;
            cone = 3.1415927f;
        } else if (tilt < 0.3f) {
            range = near * weather_rain_level_view_range;
            cone = 0.61086524f;
        } else {
            tilt = (tilt - 0.3f) * 2.0f;
            range = lerp_float_pal(near, far, tilt);
            range *= lerp_float_pal(weather_rain_level_view_range, weather_rain_down_view_range, tilt);
            cone = lerp_float_pal(0.61086524f, 3.1415927f, tilt * tilt * tilt * tilt);
        }
        {
            f32 x, y;

            polar(angle_add_pal(heading, rand_range_pal(-cone, cone)), range, &x, &y);
            offset = vu0_set_xyz(offset, vu0_join(vu0_quad_floats(x, y), vu0_pair_const_q(0, 0)));
        }
        at = vu0_add_xyz(centre, offset);
        none = vu0_xy_const(0, 0);
        from = vu0_add_xyz(at, vu0_join(none, vu0_load_z(weather_rain_ray_top_offset)));
        to = vu0_add_xyz(at, vu0_join(none, vu0_load_z(weather_rain_ray_bottom_offset)));
        if (has_plane && (u8)is_behind(&plane, at)) {
            continue;
        }
        if (!coll_test_line(&from, &to, 0x1002, 0, 0)) {
            continue;
        }
        kind = collision_hit_material();
        if (kind == 1) {
            switch (current_level) {
            case 8:
            case 28:
            case 48:
            case 68:
                kind = 0;
                collision_hit_point[0] = vu0_add_z(collision_hit_point[0], vu0_load_x(weather_rain_surface_height_raise));
                break;
            default:
                continue;
            }
        }
        vu0_normalize(&collision_hit_point[2]);
        if (height(&collision_hit_point[2]) < 0.3f) {
            continue;
        }
        point = collision_hit_point[0];
        splashes = rand_int_pal(weather_rain_min_splash_drops, weather_rain_max_splash_drops);
        switch (kind) {
        case 0:
        case 4:
        case 13:
            splashes++;
            particle_spawn_drifting_puff_pal(&point, rand_range_pal(0.1f, 0.2f), 0, -1, 5250.0f);
            break;
        }
        if (current_level == 5) {
            outer = weather_rain_splash_alpha_l05;
            inner = weather_rain_ripple_alpha_l05;
        } else {
            inner = weather_rain_ripple_alpha;
            outer = weather_rain_splash_alpha;
        }
        if (range > weather_rain_fade_start_range) {
            range = (range - weather_rain_fade_start_range) / (weather_rain_level_view_range - weather_rain_fade_start_range);
            range = range < 1.0f ? range : 1.0f;
            range = range > 0.0f ? range : 0.0f;
            range = (1.0f - range) * 0.5f + 0.5f;
            inner = lerp_int(0, weather_rain_ripple_alpha, range);
            outer = lerp_int(0, weather_rain_splash_alpha, range);
        }
        inner <<= 24;
        outer <<= 24;
        for (i = 0; i < splashes; i++) {
            f32 angle, speed, x, y;
            vu0_q way, drop, start, slow;

            angle = rand_angle_pal();
            speed = rand_range_pal(0.001f, 0.030000001f);
            polar(angle, speed, &x, &y);
            make(&way, x, y, rand_range_pal(0.020000001f, 0.050000004f));
            make(&drop, vec_x(way) * 8.0f, vec_x(way) * 8.0f, -rand_range_pal(0.0f, 0.1f));
            start = vu0_add_xyz(point, drop);
            if (i < 2) {
                f32 a, b;
                u8 *part;

                slow = vu0_scale_lit(way, 0.75f);
                a = rand_range_pal(weather_rain_ripple_start_size * 0.9f, weather_rain_ripple_start_size * 1.1f);
                b = rand_range_pal(weather_rain_ripple_end_size * 0.9f, weather_rain_ripple_end_size * 1.1f);
                part = particle_spawn_size_color_blend(&start, &slow, (rand_int_pal(10, 20) * 5 + 2) / 6, 0, weather_rain_ripple_color | inner, weather_rain_ripple_color, a * 210000.0f,
                                     b * 210000.0f, 10.0f, 0);
                if (part) {
                    part[3] = 0x48;
                    part[2] = particle_texture_table[0x2E][0];
                }
            } else {
                u8 *part;

                part = particle_spawn_size_color_blend(&start, &way, (rand_int_pal(30, 60) * 5 + 2) / 6, 2, weather_rain_splash_color | outer, weather_rain_splash_color,
                                     weather_rain_splash_drop_size * 210000.0f, rand_range_pal(weather_rain_splash_drop_size * 0.5f, weather_rain_splash_drop_size) * 210000.0f, 10.0f, 0);
                if (part) {
                    part[3] = 0x44;
                    part[2] = particle_texture_table[weather_rain_splash_texture_ids[random_next_int() & 3]][0];
                }
            }
        }
    }
}
