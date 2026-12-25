/* cflags: -ffast-math -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct Hero Hero;

typedef struct {
    u8 pad0[0x3C];
    s32 (*f3C)(Hero *, s32, s32, s32, s32);
} Methods;

struct Hero {
    u8 pad0[0x14];
    Methods *f14;
    u8 pad18[0xA0 - 0x18];
    vu0_q fA0;
    u8 padB0[0x130 - 0xB0];
    vu0_q f130;
    u8 pad140[0x10];
    vu0_q f150;
    u8 pad160[0x2E0 - 0x160];
    f32 f2E0;
    u8 pad2E4[0x3F8 - 0x2E4];
    s32 f3F8;
    u8 pad3FC[0x434 - 0x3FC];
    u8 f434;
    u8 pad435[0x1D0E - 0x435];
    u8 f1D0E;
    u8 pad1D0F[0x25CC - 0x1D0F];
    s32 f25CC;
    s32 f25D0;
    s32 f25D4;
    u8 pad25D8[0x2E14 - 0x25D8];
    f32 f2E14;
    u8 pad2E18[8];
    f32 f2E20;
    u8 pad2E24[0x2EF0 - 0x2E24];
    void *f2EF0;
};

extern vu0_q D_00239860;
extern s32 game_frame_count;
extern void hero_get_probe_line(Hero *, vu0_q *, vu0_q *, s32, f32, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, void *, s32);
extern s32 func_00445AB0(void);
extern void hero_play_sound(Hero *, s32, s32);

/* Whether he comes up to the surface from below. */
static __inline__ u8 rises(Hero *hero) {
    s32 r = 0;

    if (hero->f25D0 != 1 && vu0_lane_z(hero->f150) > 0.0f && hero->f2E0 - 0.4f < vu0_lane_z(hero->fA0)) {
        r = 1;
    }
    return r;
}

/* Whether his feet pass the surface on the way down. */
static __inline__ u8 falls_in(Hero *hero, vu0_q pos, f32 surface) {
    s32 r;
    f32 line = vec_z(pos) + 0.45f;
    f32 fall = fabs_asm(vu0_lane_z(hero->f130)) + 0.07f;
    f32 slack = 0.2f;

    slack = slack < fall ? fall : slack;
    r = 0;
    if (fabs_asm(surface - line) < slack && (hero->f25D4 != 4 || hero->f1D0E != 0)
        && hero->f2E14 > 0.8f && vu0_lane_z(hero->f150) < 0.0f) {
        r = 1;
    }
    return r;
}

/* Whether he is far under the surface already. */
static __inline__ u8 is_deep(Hero *hero, vu0_q pos, f32 surface) {
    s32 r = 0;

    if (vec_z(pos) < surface - 0.8f && hero->f2E14 > 0.8f && (hero->f25D4 != 4 || hero->f1D0E != 0)) {
        r = 1;
    }
    return r;
}

/* Whether his feet are a distance below the surface. */
static __inline__ u8 is_below(f32 z, f32 top) {
    return z < top;
}

/* Tests whether the hero gets into the water he stands or falls in, and starts that state. */
s32 func_0053D788(Hero *hero) {
    vu0_q from[1], to[1];
    s32 enters;

    if (hero->f25CC == 0x76 || hero->f25CC == 0x6A) {
        return 0;
    }
    enters = 0;
    if (hero->f434 != 0) {
        if (hero->f25D4 == 0x11) {
            enters = rises(hero);
        } else if (hero->f25D4 != 0x12 && hero->f25D4 != 3) {
            enters = falls_in(hero, hero->fA0, hero->f2E0);
            if (is_deep(hero, hero->fA0, hero->f2E0)) {
                enters = 1;
            }
        }
    }
    if (hero->f25CC == 0x12 && hero->f1D0E != 0) {
        if (is_below(vu0_lane_z(hero->fA0), hero->f2E0 - 0.7f)) {
            enters = 1;
        }
    }
    if (hero->f25D4 != 0x11 && hero->f25D4 != 0x12 && hero->f25D4 != 7 && hero->f25CC != 0x12
        && (game_frame_count & 0xF) == 0) {
        f32 length = 4.0f;

        if (game_frame_count % 63 == 0) {
            length = 16.0f;
        }
        hero_get_probe_line(hero, from, to, 0, length, 1.3f);
        if (coll_test_line(from, to, 2, hero->f2EF0, 0) && !func_00445AB0()) {
            from[0] = vu0_set_z(from[0], vu0_float_x(vu0_lane_z(D_00239860) - 0.01f));
            if (!coll_test_line(from, to, 2, hero->f2EF0, 0)) {
                if (hero->f25D4 == 0x14 || hero->f2E20 == 0.0f) {
                    hero->f14->f3C(hero, 0x6A, 1, 0, 1);
                } else {
                    hero->f14->f3C(hero, 0x33, 1, 0, 1);
                }
                return 1;
            }
        }
    }
    if (enters) {
        if (hero->f25D4 == 0x14 || hero->f2E20 == 0.0f) {
            hero->f14->f3C(hero, 0x6A, 1, 0, 1);
            hero->f3F8 = 0x3A;
        } else {
            hero->f14->f3C(hero, 0x36, 1, 0, 1);
        }
        hero_play_sound(hero, 3, 0);
    }
    return enters;
}
