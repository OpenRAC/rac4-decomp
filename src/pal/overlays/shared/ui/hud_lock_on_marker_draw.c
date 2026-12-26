/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xC0];
    vu0_q up_direction;
} Moby;

typedef struct {
    f32 health;
    s32 max_health;
    u8 pad08[0xC];
    f32 radius;
} LockOnTargetHealth;

typedef struct {
    u8 pad00[0x5F0];
    Moby *auto_aim_target;
    u8 pad5F4[0x2C];
    Moby *lock_marker_target;
    f32 lock_marker_blend;
    f32 lock_marker_angle;
    u8 pad62C[0x31F0 - 0x62C];
} Player;

typedef struct {
    vu0_q position;
    u8 pad10[0x460];
} LockOnViewer;

extern Player hero_list[];
extern LockOnViewer mp_players_pal[];
extern s32 screen_info[];
f32 lock_on_marker_size_per_angle = 350.0f;
f32 lock_on_marker_max_size = 128.0f;
f32 lock_on_marker_min_size = 16.0f;
f32 lock_on_marker_appear_rate = 6.0f;
s32 lock_on_ring_colors = 0x40808080;
s32 lock_on_ring_start_colors = 0x808080;
f32 lock_on_ring_start_scales = 2.0f;
f32 lock_on_third_ring_angle = 45.0f;
f32 lock_on_ring_spin_speed = 45.0f;
s32 D_L00_0021E3BC = 5;
s32 lock_on_health_arc_first_outer_color = 0x100;
s32 lock_on_health_arc_second_outer_color = 0x2000100;
s32 lock_on_health_arc_third_outer_color = 0x100;
s32 lock_on_health_arc_fourth_outer_color = 0x2000100;
s32 lock_on_arc_inner_radius_factor = 12;
s32 lock_on_arc_outer_radius_factor = 14;
s32 lock_on_health_arc_fill_color = 0x60000080;
s32 D_L00_0021E3DC = 0x60008000;
f32 lock_on_arc_reference_radius = 6.0f;
f32 lock_on_arc_angle_multiplier = 2.0f;

f32 math_approach(f32 *, f32, f32);
f32 angle_add_pal(f32, f32);
f32 angle_sub_pal(f32, f32);
f32 math_atan2_pal(f32, f32);
LockOnTargetHealth *moby_get_damage_vars_pal(Moby *);
vu0_q view_project_point(vu0_q);
u64 texture_cache_get_tex0(s32, s32);
s32 color_mix_pal(s32, s32, f32);
void screen_picture_draw_rotated(f32, f32, f32, f32, f32, s32, s32, u64, s32, s32, s32, s32, f32, f32);
void draw_ring_sector(s64, s64, s32, s32, s32 *, s32 *, s32, s32, f32, f32);

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* A rate per second as a step of one frame. */
static __inline__ f32 per_frame(f32 rate) {
    return rate * 0.020000001f;
}

/* Draws the lock-on marker of a player: three turning rings around the target that shrink onto it,
   and an arc with its health. */
void hud_lock_on_marker_draw(s32 player_index) {
    Player *player = &hero_list[player_index];
    Moby *target;
    LockOnTargetHealth *health;
    f32 max_health, health_left, radius, distance, size;
    vu0_q center, screen, spot, place;
    s32 i;

    if (player->auto_aim_target == 0 && player->lock_marker_blend == 0.0f) {
        return;
    }
    if (player->auto_aim_target != player->lock_marker_target) {
        math_approach(&player->lock_marker_blend, 0.0f, per_frame(lock_on_marker_appear_rate));
        if (player->lock_marker_blend <= 0.0f) {
            player->lock_marker_target = player->auto_aim_target;
        }
    } else if (player->auto_aim_target != 0 && player->lock_marker_blend < 1.0f) {
        math_approach(&player->lock_marker_blend, 1.0f, per_frame(lock_on_marker_appear_rate));
        player->lock_marker_angle = angle_add_pal(player->lock_marker_angle, per_frame(lock_on_ring_spin_speed * 0.017453292f));
    }
    player->lock_marker_angle = angle_add_pal(player->lock_marker_angle, per_frame(lock_on_ring_spin_speed * 0.017453292f));
    target = player->lock_marker_target;
    if (target == 0 || player->lock_marker_blend == 0.0f) {
        return;
    }
    health_left = 0.0f;
    health = moby_get_damage_vars_pal(target);
    max_health = health_left;
    if (health != 0) {
        center = vu0_add_xyz(vu0_resize_copy(target->up_direction, health->radius), target->position);
        max_health = health->max_health;
        health_left = health->health;
    } else {
        center = target->position;
    }
    screen = view_project_point(center);
    radius = 0.75f;
    spot = vu0_pack(vu0_pair_floats((vec_x(screen) - (f32)screen_info[4]) * 0.0625f,
                                    (vec_y(screen) - (f32)screen_info[5]) * 0.0625f), vu0_pair_const(0, 0));
    if (health != 0) {
        radius = health->radius;
    }
    radius = radius < 2.0f ? radius : 2.0f;
    distance = length(vu0_sub_xyz(mp_players_pal[player_index].position, target->position));
    size = math_atan2_pal(distance, radius) * lock_on_marker_size_per_angle;
    size = size > lock_on_marker_max_size ? lock_on_marker_max_size : size;
    size = size < lock_on_marker_min_size ? lock_on_marker_min_size : size;
    place = spot;
    for (i = 0; i < 3; i++) {
        f32 angle, extent;
        u64 texture;
        s32 color;

        switch (i) {
        case 0:
            angle = player->lock_marker_angle;
            break;
        case 1:
            angle = -player->lock_marker_angle;
            break;
        case 2:
        default:
            angle = lock_on_third_ring_angle * 0.017453292f;
            break;
        }
        texture = texture_cache_get_tex0(i + 0x33, 1);
        color = color_mix_pal((&lock_on_ring_start_colors)[i], (&lock_on_ring_colors)[i], player->lock_marker_blend);
        extent = (((&lock_on_ring_start_scales)[i] - 1.0f) * (1.0f - player->lock_marker_blend) + 1.0f) * size;
        screen_picture_draw_rotated(vec_x(place), vec_y(place), extent, extent, angle, 0x40, 0x40, texture, 0xFFFFF3, color, 0, 0, 0.0f, 0.0f);
        screen_picture_draw_rotated(vec_x(place), vec_y(place), extent, extent, angle_add_pal(angle, 1.5707964f), 0x40, 0x40, texture, 0xFFFFF3, color, 0, 0, 0.0f, 0.0f);
        screen_picture_draw_rotated(vec_x(place), vec_y(place), extent, extent, angle_add_pal(angle, 3.1415927f), 0x40, 0x40, texture, 0xFFFFF3, color, 0, 0, 0.0f, 0.0f);
        screen_picture_draw_rotated(vec_x(place), vec_y(place), extent, extent, angle_sub_pal(angle, 1.5707964f), 0x40, 0x40, texture, 0xFFFFF3, color, 0, 0, 0.0f, 0.0f);
    }
    if (max_health != 0.0f) {
        s32 inner[4];
        s32 outer[4];
        s64 x, y;
        s32 color;
        f32 half, end;

        outer[0] = lock_on_health_arc_first_outer_color;
        outer[1] = lock_on_health_arc_second_outer_color;
        outer[2] = lock_on_health_arc_third_outer_color;
        outer[3] = lock_on_health_arc_fourth_outer_color;
        color = color_mix_pal(lock_on_health_arc_fill_color & 0xFFFFFF, lock_on_health_arc_fill_color, player->lock_marker_blend);
        inner[3] = color;
        inner[2] = color;
        inner[1] = color;
        inner[0] = color;
        x = (s32)vec_x(screen);
        y = (s32)vec_y(screen);
        half = lock_on_arc_angle_multiplier * math_atan2_pal(lock_on_arc_reference_radius, max_health);
        draw_ring_sector((s32)x, (s32)y, (s32)(size * (f32)lock_on_arc_inner_radius_factor), (s32)(size * (f32)lock_on_arc_outer_radius_factor), inner, outer, D_L00_0021E3BC, 0x10, half, -half);
        color = color_mix_pal(D_L00_0021E3DC & 0xFFFFFF, D_L00_0021E3DC, player->lock_marker_blend);
        inner[3] = color;
        inner[2] = color;
        inner[1] = color;
        inner[0] = color;
        end = health_left / max_health;
        end = half - (half + half) * end;
        draw_ring_sector((s32)x, (s32)y, (s32)(size * (f32)lock_on_arc_inner_radius_factor), (s32)(size * (f32)lock_on_arc_outer_radius_factor), inner, outer, D_L00_0021E3BC, 0x10, half, end);
    }
}
