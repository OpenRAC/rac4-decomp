/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 pad0[0xA0];
    vu0_q position;
    u8 padB0[0x130 - 0xB0];
    vu0_q velocity;
    u8 pad140[0x2FE - 0x140];
    s16 airborne_frames;
    u8 pad300[0x3D0 - 0x300];
    s16 edge_guard_timer;
    u8 pad3D2[0x437 - 0x3D2];
    u8 b437;
    u8 pad438[0x25CC - 0x438];
    s32 state;
    u8 pad25D0[0x25D4 - 0x25D0];
    s32 state_type;
    u8 pad25D8[0x2E08 - 0x25D8];
    f32 stick_amount;
    u8 pad2E0C[0x2EF0 - 0x2E0C];
    s32 moby;
} Hero;

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0x20];
    vu0_q normal;
} CollisionHit;

extern CollisionHit coll_hit;
extern f32 hero_get_ground_speed(Hero *, vu0_q *);
extern void hero_set_ground_length(Hero *, vu0_q *, vu0_q *, f32);
extern void hero_get_point_ahead(Hero *, vu0_q *, vu0_q *, f32);
extern void hero_set_point_height(Hero *, vu0_q *, vu0_q *, f32);
extern void hero_offset_up(Hero *, vu0_q *, vu0_q *, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern f32 hero_get_slope_angle(Hero *, vu0_q *);
extern void hero_scale_velocities(Hero *, f32);

/* Probes downward a little ahead of the moving hero (at least min_distance away) and, when no
   walkable ground is there, stops him and returns 1. */
s32 hero_stop_before_drop(Hero *hero, f32 lookahead, f32 min_distance, f32 depth) {
    vu0_q top;
    vu0_q bottom;
    s32 should_stop;

    if (hero_get_ground_speed(hero, &hero->velocity) == 0.0f) {
        return 0;
    }
    if (hero->stick_amount > 0.5f) {
        if (hero->state_type != 6 && hero->edge_guard_timer == 0 && hero->b437 == 0) {
            return 0;
        }
    }
    if (hero->airborne_frames != 0 && hero->state != 0x7D) {
        return 0;
    }
    top = vu0_scale_xyz(hero->velocity, vu0_float_x(lookahead));
    if (0.0f < min_distance && hero_get_ground_speed(hero, &top) < min_distance) {
        hero_set_ground_length(hero, &top, &top, 0.0f);
        hero_get_point_ahead(hero, &top, &top, min_distance);
    }
    hero_set_point_height(hero, &top, &top, 0.0f);
    should_stop = 1;
    { vu0_q *low = &bottom;
    *low = top = vu0_add_xyz(top, hero->position);
    hero_offset_up(hero, &top, &top, 0.3f);
    hero_offset_up(hero, low, low, -depth); }
    if (coll_test_line(&top, &bottom, 4, hero->moby, 0) != 0) {
        CollisionHit *hit = &coll_hit;
        if (hit->f1C > 0) {
            if (hero_get_slope_angle(hero, &hit->normal) <= 0.87266463f || hero->state == 0x7D) {
                should_stop = 0;
            }
        }
    }
    if (should_stop == 0) {
        return 0;
    }
    hero_scale_velocities(hero, 0.0f);
    return 1;
}
