/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q fA0;
    u8 padB0[0x130 - 0xB0];
    vu0_q f130;
    u8 pad140[0x204 - 0x140];
    f32 f204;
    u8 pad208[0x250 - 0x208];
    vu0_q f250;
    u8 pad260[0x2659 - 0x260];
    u8 f2659;
} Hero;

extern vu0_q D_00239760;
extern void func_00476C80(vu0_q *, vu0_q *);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 quadratic_solve(f32, f32, f32, f32 *, f32 *);
extern f32 func_00524B88(Hero *, vu0_q *);

/* Returns the ticks until the hero lands, from his speed, the gravity and the ground's height, or the limit if he does not. */
f32 func_005232C0(Hero *hero, f32 limit, f32 gravity, f32 ground) {
    switch (hero->f2659) {
    case 0:
        if (ground < 0.0f) {
            vu0_q end, start;

            end = vu0_scale_xyz(hero->f130, vu0_float_x(limit));
            end = vu0_sub_z(end, vu0_float_x((limit * limit + limit) * 0.5f * gravity));
            end = vu0_add_xyz(end, hero->fA0);
            func_00476C80(&hero->fA0, &end);
            start = hero->fA0;
            start = vu0_add_z(start, vu0_float_x(hero->f204 * 2.9f));
            if (coll_test_line(&start, &end, 0x22, 0, 0)) {
                ground = vu0_lane_z(D_00239760);
            }
        }
        if (ground > 0.0f) {
            f32 first, second;
            f32 drop = vu0_lane_z(hero->fA0) - ground;
            f32 half;

            if (drop < 0.01f) {
                return 0.0f;
            }
            half = gravity * -0.5f;
            if (quadratic_solve(half, vu0_lane_z(hero->f130) - half, drop, &first, &second) > 0 && first > 0.0f) {
                return first;
            }
        }
        break;
    case 1: {
        vu0_q end, down;

        down = hero->f250;
        down = vu0_resize_at(&down, gravity);
        down = vu0_scale_xyz(down, vu0_const_x(0xBF800000));
        end = vu0_scale_xyz(hero->f130, vu0_float_x(limit));
        down = vu0_scale_xyz(down, vu0_float_x((limit * limit + limit) * 0.5f * gravity));
        end = vu0_add_xyz(down, end);
        end = vu0_add_xyz(hero->fA0, end);
        func_00476C80(&hero->fA0, &end);
        if (coll_test_line(&hero->fA0, &end, 0x22, 0, 0)) {
            f32 first, second;
            f32 half = gravity * -0.5f;
            f32 speed = func_00524B88(hero, &hero->f130) - half;
            f32 drop = func_00524B88(hero, &hero->fA0) - func_00524B88(hero, &D_00239760);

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

        down = vu0_sub_xyz(hero->fA0, vu0_join(xy, zw));
        down = vu0_resize_at(&down, gravity);
        down = vu0_scale_xyz(down, vu0_const_x(0xBF800000));
        end = vu0_scale_xyz(hero->f130, vu0_float_x(limit));
        down = vu0_scale_xyz(down, vu0_float_x((limit * limit + limit) * 0.5f * gravity));
        end = vu0_add_xyz(down, end);
        end = vu0_add_xyz(hero->fA0, end);
        func_00476C80(&hero->fA0, &end);
        if (coll_test_line(&hero->fA0, &end, 0x22, 0, 0)) {
            f32 first, second;
            f32 half = gravity * -0.5f;
            f32 speed = func_00524B88(hero, &hero->f130) - half;
            f32 drop = func_00524B88(hero, &hero->fA0) - func_00524B88(hero, &D_00239760);

            if (quadratic_solve(half, speed, drop, &first, &second) > 0 && first > 0.0f) {
                return first;
            }
        }
        break;
    }
    }
    return limit;
}
