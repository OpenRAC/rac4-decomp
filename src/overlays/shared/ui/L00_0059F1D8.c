/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q f10;
    u8 pad20[0xC0];
    vu0_q fE0;
} Moby;

typedef struct {
    f32 f0;
    s32 f4;
    u8 pad08[0xC];
    f32 f14;
} Health;

typedef struct {
    u8 pad00[0x5F0];
    Moby *f5F0;
    u8 pad5F4[0x2C];
    Moby *f620;
    f32 f624;
    f32 f628;
    u8 pad62C[0x31F0 - 0x62C];
} Player;

typedef struct {
    vu0_q f0;
    u8 pad10[0x460];
} View;

extern Player hero_list[];
extern View mp_players[];
extern s32 screen_info[];
f32 D_0021E2F4 = 350.0f;
f32 D_0021E2F8 = 128.0f;
f32 D_0021E2FC = 16.0f;
f32 D_0021E300 = 6.0f;
s32 D_0021E308 = 0x40808080;
s32 D_0021E318 = 0x808080;
f32 D_0021E328 = 2.0f;
f32 D_0021E334 = 45.0f;
f32 D_0021E338 = 45.0f;
s32 D_0021E33C = 5;
s32 D_0021E340 = 0x100;
s32 D_0021E344 = 0x2000100;
s32 D_0021E348 = 0x100;
s32 D_0021E34C = 0x2000100;
s32 D_0021E350 = 12;
s32 D_0021E354 = 14;
s32 D_0021E358 = 0x60000080;
s32 D_0021E35C = 0x60008000;
f32 D_0021E360 = 6.0f;
f32 D_0021E364 = 2.0f;

f32 math_approach(f32 *, f32, f32);
f32 angle_add(f32, f32);
f32 angle_sub(f32, f32);
f32 math_atan2(f32, f32);
Health *func_00476690(Moby *);
vu0_q func_L00_005AB750(vu0_q);
u64 func_00448F98(s32, s32);
s32 color_mix(s32, s32, f32);
void screen_picture_draw_rotated(f32, f32, f32, f32, f32, s32, s32, u64, s32, s32, s32, s32, f32, f32);
void func_L00_005B2528(s64, s64, s32, s32, s32 *, s32 *, s32, s32, f32, f32);

static __inline__ f32 length(vu0_q v) {
    vu0_q saved[2];
    s32 acc;

    return vu0_read_x(vu0_sqrt(vu0_sum_acc(vu0_mul(v, v), vu0_ones(), acc), saved));
}

/* A rate per second as a step of one frame. */
static __inline__ f32 per_frame(f32 rate) {
    return rate * 0.016666668f;
}

/* Draws the lock-on marker of a player: three turning rings around the target that shrink onto it,
   and an arc with its health. */
void func_L00_0059F1D8(s32 player_index) {
    Player *player = &hero_list[player_index];
    Moby *target;
    Health *health;
    f32 max_health, health_left, radius, distance, size;
    vu0_q center, screen, spot, place;
    s32 i;

    if (player->f5F0 == 0 && player->f624 == 0.0f) {
        return;
    }
    if (player->f5F0 != player->f620) {
        math_approach(&player->f624, 0.0f, per_frame(D_0021E300));
        if (player->f624 <= 0.0f) {
            player->f620 = player->f5F0;
        }
    } else if (player->f5F0 != 0 && player->f624 < 1.0f) {
        math_approach(&player->f624, 1.0f, per_frame(D_0021E300));
        player->f628 = angle_add(player->f628, per_frame(D_0021E338 * 0.017453292f));
    }
    player->f628 = angle_add(player->f628, per_frame(D_0021E338 * 0.017453292f));
    target = player->f620;
    if (target == 0 || player->f624 == 0.0f) {
        return;
    }
    health_left = 0.0f;
    health = func_00476690(target);
    max_health = health_left;
    if (health != 0) {
        center = vu0_add_xyz(vu0_resize_copy(target->fE0, health->f14), target->f10);
        max_health = health->f4;
        health_left = health->f0;
    } else {
        center = target->f10;
    }
    screen = func_L00_005AB750(center);
    radius = 0.75f;
    spot = vu0_pack(vu0_pair_floats((vec_x(screen) - (f32)screen_info[4]) * 0.0625f,
                                    (vec_y(screen) - (f32)screen_info[5]) * 0.0625f), vu0_pair_const(0, 0));
    if (health != 0) {
        radius = health->f14;
    }
    radius = radius < 2.0f ? radius : 2.0f;
    distance = length(vu0_sub_xyz(mp_players[player_index].f0, target->f10));
    size = math_atan2(distance, radius) * D_0021E2F4;
    size = size > D_0021E2F8 ? D_0021E2F8 : size;
    size = size < D_0021E2FC ? D_0021E2FC : size;
    place = spot;
    for (i = 0; i < 3; i++) {
        f32 angle, extent;
        u64 texture;
        s32 color;

        switch (i) {
        case 0:
            angle = player->f628;
            break;
        case 1:
            angle = -player->f628;
            break;
        case 2:
        default:
            angle = D_0021E334 * 0.017453292f;
            break;
        }
        texture = func_00448F98(i + 0x33, 1);
        color = color_mix((&D_0021E318)[i], (&D_0021E308)[i], player->f624);
        extent = (((&D_0021E328)[i] - 1.0f) * (1.0f - player->f624) + 1.0f) * size;
        screen_picture_draw_rotated(vec_x(place), vec_y(place), extent, extent, angle, 0x40, 0x40, texture, 0xFFFFF3, color, 0, 0, 0.0f, 0.0f);
        screen_picture_draw_rotated(vec_x(place), vec_y(place), extent, extent, angle_add(angle, 1.5707964f), 0x40, 0x40, texture, 0xFFFFF3, color, 0, 0, 0.0f, 0.0f);
        screen_picture_draw_rotated(vec_x(place), vec_y(place), extent, extent, angle_add(angle, 3.1415927f), 0x40, 0x40, texture, 0xFFFFF3, color, 0, 0, 0.0f, 0.0f);
        screen_picture_draw_rotated(vec_x(place), vec_y(place), extent, extent, angle_sub(angle, 1.5707964f), 0x40, 0x40, texture, 0xFFFFF3, color, 0, 0, 0.0f, 0.0f);
    }
    if (max_health != 0.0f) {
        s32 inner[4];
        s32 outer[4];
        s64 x, y;
        s32 color;
        f32 half, end;

        outer[0] = D_0021E340;
        outer[1] = D_0021E344;
        outer[2] = D_0021E348;
        outer[3] = D_0021E34C;
        color = color_mix(D_0021E358 & 0xFFFFFF, D_0021E358, player->f624);
        inner[3] = color;
        inner[2] = color;
        inner[1] = color;
        inner[0] = color;
        x = (s32)vec_x(screen);
        y = (s32)vec_y(screen);
        half = D_0021E364 * math_atan2(D_0021E360, max_health);
        func_L00_005B2528((s32)x, (s32)y, (s32)(size * (f32)D_0021E350), (s32)(size * (f32)D_0021E354), inner, outer, D_0021E33C, 0x10, half, -half);
        color = color_mix(D_0021E35C & 0xFFFFFF, D_0021E35C, player->f624);
        inner[3] = color;
        inner[2] = color;
        inner[1] = color;
        inner[0] = color;
        end = health_left / max_health;
        end = half - (half + half) * end;
        func_L00_005B2528((s32)x, (s32)y, (s32)(size * (f32)D_0021E350), (s32)(size * (f32)D_0021E354), inner, outer, D_0021E33C, 0x10, half, end);
    }
}
