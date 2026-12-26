/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q f10;
} Link;

typedef struct {
    u8 pad0[0x2EF0];
    Link *moby;
} Hero;

typedef struct {
    u8 pad0[4];
    u32 hero_uid;
    u8 pad8[0x34 - 8];
    f32 ring_phase;
    s32 frames_left;
} LinkRingVars;

typedef struct {
    u8 pad0[0xAC];
    LinkRingVars *pvars;
    u8 padB0[0x10];
    vu0_q rows[3];
} Moby;

extern s32 draw_camera;
extern Hero *hero_find_by_uid(u32);
extern void tube_draw(s32 *, vu0_q *, s32, s32, s32, s32, f32);

/* Copies the three rows of a rotation. */
static __inline__ void copy_rows(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
    to[2] = from[2];
}

/* The ring's colour, its alpha faded down from top. */
static __inline__ s32 ring_colour(u8 top, f32 fade) {
    return ((s32)(top * fade) << 24) | 0xAD7EC;
}

/* Draws the five fading rings around the hero's link while the effect has frames left. */
void weapon_pickup_draw_link_rings(Moby *moby) {
    LinkRingVars *vars = moby->pvars;
    vu0_q m[4];
    vu0_q ring[4];
    Hero *hero;
    s32 i, top;

    if (vars->frames_left > 0) {
        hero = hero_find_by_uid(vars->hero_uid);
        copy_rows(m, moby->rows);
        vu0_store_unit(&m[3]);
        if (hero != 0) {
            u64 xy = vu0_pair_const(0, 0);
            u64 zw = vu0_pair_const(0x3F800000, 0);

            m[3] = vu0_add_xyz(hero->moby->f10, vu0_pack(xy, zw));
        }
        {
            vu0_q larger = vu0_const_x(0x3FC00000);

            m[0] = vu0_scale_xyz(m[0], larger);
            m[1] = vu0_scale_xyz(m[1], larger);
            m[2] = vu0_scale_xyz(m[2], vu0_const_x(0xC0800000));
        }
        for (i = 0, top = 0x75; i < 5; i++) {
            f32 t;
            f32 fade;

            ring[0] = m[0];
            ring[1] = m[1];
            ring[2] = m[2];
            ring[3] = m[3];
            t = vars->ring_phase;
            if (t < 0.0f) t += 30.0f;
            t += i * 10.0f;
            if (t > 30.0f) t -= 30.0f;
            t /= 30.0f;
            ring[0] = vu0_scale_xyz(ring[0], vu0_float_x(t + t));
            ring[1] = vu0_scale_xyz(ring[1], vu0_float_x(t + t));
            ring[3] = vu0_add_z(ring[3], vu0_float_x(-t));
            fade = (1.5f - t) * (vars->frames_left / 30.0f);
            tube_draw(&draw_camera, ring, 0x2B, ring_colour(top, fade), 6, 0, 4.0f);
        }
        vars->ring_phase += 1.0f;
        vars->frames_left--;
        if (vars->ring_phase > 30.0f) vars->ring_phase = 0.0f;
    }
}
