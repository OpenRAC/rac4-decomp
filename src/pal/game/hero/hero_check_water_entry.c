/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    s32 (*set_state)(Hero *, s32, s32, s32, s32);
} HeroMethods;

struct Hero {
    u8 pad0[0x14];
    HeroMethods *methods;
    u8 pad18[0xA0 - 0x18];
    vu0_q position;
    u8 padB0[0x130 - 0xB0];
    vu0_q velocity;
    u8 pad140[0x10];
    vu0_q f150;
    u8 pad160[0x2E0 - 0x160];
    f32 water_height;
    u8 pad2E4[0x3F8 - 0x2E4];
    s32 death_delay_timer;
    u8 pad3FC[0x434 - 0x3FC];
    u8 water_surface;
    u8 pad435[0x1D0E - 0x435];
    u8 jump_falling;
    u8 pad1D0F[0x25CC - 0x1D0F];
    s32 state;
    s32 substate;
    s32 state_type;
    u8 pad25D8[0x2E14 - 0x25D8];
    f32 f2E14;
    u8 pad2E18[8];
    f32 health;
    u8 pad2E24[0x2EF0 - 0x2E24];
    void *moby;
};

extern vu0_q coll_hit_point;
extern s32 game_frame_count;
extern void hero_get_probe_line(Hero *, vu0_q *, vu0_q *, s32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 collision_hit_material(void);
extern void hero_play_sound(Hero *, s32, s32);

/* Whether he comes up to the surface from below. */
static __inline__ u8 rises(Hero *hero) {
    s32 r = 0;

    if (hero->substate != 1 && vu0_lane_z(hero->f150) > 0.0f && hero->water_height - 0.4f < vu0_lane_z(hero->position)) {
        r = 1;
    }
    return r;
}

/* Whether his feet pass the surface on the way down. */
static __inline__ u8 falls_in(Hero *hero, vu0_q pos, f32 surface) {
    s32 r;
    f32 line = vec_z(pos) + 0.45f;
    f32 fall = fabs_asm(vu0_lane_z(hero->velocity)) + 0.07f;
    f32 slack = 0.2f;

    slack = slack < fall ? fall : slack;
    r = 0;
    if (fabs_asm(surface - line) < slack && (hero->state_type != 4 || hero->jump_falling != 0)
        && hero->f2E14 > 0.8f && vu0_lane_z(hero->f150) < 0.0f) {
        r = 1;
    }
    return r;
}

/* Whether he is far under the surface already. */
static __inline__ u8 is_deep(Hero *hero, vu0_q pos, f32 surface) {
    s32 r = 0;

    if (vec_z(pos) < surface - 0.8f && hero->f2E14 > 0.8f && (hero->state_type != 4 || hero->jump_falling != 0)) {
        r = 1;
    }
    return r;
}

/* Whether his feet are a distance below the surface. */
static __inline__ u8 is_below(f32 z, f32 top) {
    return z < top;
}

/* Tests whether the hero gets into the water he stands or falls in, and starts that state. */
s32 hero_check_water_entry(Hero *hero) {
    vu0_q from[1], to[1];
    s32 enters;

    if (hero->state == 0x76 || hero->state == 0x6A) {
        return 0;
    }
    enters = 0;
    if (hero->water_surface != 0) {
        if (hero->state_type == 0x11) {
            enters = rises(hero);
        } else if (hero->state_type != 0x12 && hero->state_type != 3) {
            enters = falls_in(hero, hero->position, hero->water_height);
            if (is_deep(hero, hero->position, hero->water_height)) {
                enters = 1;
            }
        }
    }
    if (hero->state == 0x12 && hero->jump_falling != 0) {
        if (is_below(vu0_lane_z(hero->position), hero->water_height - 0.7f)) {
            enters = 1;
        }
    }
    if (hero->state_type != 0x11 && hero->state_type != 0x12 && hero->state_type != 7 && hero->state != 0x12
        && (game_frame_count & 0xF) == 0) {
        f32 length = 4.0f;

        if (game_frame_count % 63 == 0) {
            length = 16.0f;
        }
        hero_get_probe_line(hero, from, to, 0, length, 1.3f);
        if (coll_test_line(from, to, 2, hero->moby, 0) && !collision_hit_material()) {
            from[0] = vu0_set_z(from[0], vu0_float_x(vu0_lane_z(coll_hit_point) - 0.01f));
            if (!coll_test_line(from, to, 2, hero->moby, 0)) {
                if (hero->state_type == 0x14 || hero->health == 0.0f) {
                    hero->methods->set_state(hero, 0x6A, 1, 0, 1);
                } else {
                    hero->methods->set_state(hero, 0x33, 1, 0, 1);
                }
                return 1;
            }
        }
    }
    if (enters) {
        if (hero->state_type == 0x14 || hero->health == 0.0f) {
            hero->methods->set_state(hero, 0x6A, 1, 0, 1);
            hero->death_delay_timer = 0x3A;
        } else {
            hero->methods->set_state(hero, 0x36, 1, 0, 1);
        }
        hero_play_sound(hero, 3, 0);
    }
    return enters;
}
