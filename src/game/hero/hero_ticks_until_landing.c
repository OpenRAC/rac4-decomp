/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x130 - 0xB0];
    vu0_q velocity;
    u8 pad140[0x204 - 0x140];
    f32 radius;
    u8 pad208[0x250 - 0x208];
    vu0_q f250;
    u8 pad260[0x2659 - 0x260];
    u8 gravity_mode;
} Hero;

extern vu0_q coll_hit_point;
extern void line_clip_end_above_floor(vu0_q *, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 quadratic_solve(f32, f32, f32, f32 *, f32 *);
extern f32 hero_get_point_height(Hero *, vu0_q *);

/* Returns the ticks until the hero lands, from his speed, the gravity and the ground's height, or the limit if he does not. */
f32 hero_ticks_until_landing(Hero *hero, f32 limit, f32 gravity, f32 ground) {
    switch (hero->gravity_mode) {
    case 0:
        if (ground < 0.0f) {
            vu0_q end, start;

            end = vu0_scale_xyz(hero->velocity, vu0_float_x(limit));
            end = vu0_sub_z(end, vu0_float_x((limit * limit + limit) * 0.5f * gravity));
            end = vu0_add_xyz(end, hero->position);
            line_clip_end_above_floor(&hero->position, &end);
            start = hero->position;
            start = vu0_add_z(start, vu0_float_x(hero->radius * 2.9f));
            if (coll_test_line(&start, &end, 0x22, 0, 0)) {
                ground = vu0_lane_z(coll_hit_point);
            }
        }
        if (ground > 0.0f) {
            f32 first, second;
            f32 drop = vu0_lane_z(hero->position) - ground;
            f32 half;

            if (drop < 0.01f) {
                return 0.0f;
            }
            half = gravity * -0.5f;
            if (quadratic_solve(half, vu0_lane_z(hero->velocity) - half, drop, &first, &second) > 0 && first > 0.0f) {
                return first;
            }
        }
        break;
    case 1: {
        vu0_q end, down;

        down = hero->f250;
        down = vu0_resize_at(&down, gravity);
        down = vu0_scale_xyz(down, vu0_const_x(0xBF800000));
        end = vu0_scale_xyz(hero->velocity, vu0_float_x(limit));
        down = vu0_scale_xyz(down, vu0_float_x((limit * limit + limit) * 0.5f * gravity));
        end = vu0_add_xyz(down, end);
        end = vu0_add_xyz(hero->position, end);
        line_clip_end_above_floor(&hero->position, &end);
        if (coll_test_line(&hero->position, &end, 0x22, 0, 0)) {
            f32 first, second;
            f32 half = gravity * -0.5f;
            f32 speed = hero_get_point_height(hero, &hero->velocity) - half;
            f32 drop = hero_get_point_height(hero, &hero->position) - hero_get_point_height(hero, &coll_hit_point);

            if (quadratic_solve(half, speed, drop, &first, &second) > 0 && first > 0.0f) {
                return first;
            }
        }
        break;
    }
    case 2: {
        vu0_q end, down;
        vu0_q xy = vu0_xy_const(0x42C80000, 0x42C80000);
        vu0_q zw = vu0_z_const(0x42C80000);

        down = vu0_sub_xyz(hero->position, vu0_join(xy, zw));
        down = vu0_resize_at(&down, gravity);
        down = vu0_scale_xyz(down, vu0_const_x(0xBF800000));
        end = vu0_scale_xyz(hero->velocity, vu0_float_x(limit));
        down = vu0_scale_xyz(down, vu0_float_x((limit * limit + limit) * 0.5f * gravity));
        end = vu0_add_xyz(down, end);
        end = vu0_add_xyz(hero->position, end);
        line_clip_end_above_floor(&hero->position, &end);
        if (coll_test_line(&hero->position, &end, 0x22, 0, 0)) {
            f32 first, second;
            f32 half = gravity * -0.5f;
            f32 speed = hero_get_point_height(hero, &hero->velocity) - half;
            f32 drop = hero_get_point_height(hero, &hero->position) - hero_get_point_height(hero, &coll_hit_point);

            if (quadratic_solve(half, speed, drop, &first, &second) > 0 && first > 0.0f) {
                return first;
            }
        }
        break;
    }
    }
    return limit;
}
