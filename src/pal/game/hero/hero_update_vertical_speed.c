/* cflags: -mvu0-use-vf0-vf6 @divpad -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    f32 speed;
    f32 step;
    s32 count;
    s32 pad;
} SpeedKey;

typedef struct {
    s32 start;
    s32 end;
    u8 pad8[0xC];
    SpeedKey *keys;
    s32 index;
    s32 time;
    f32 speed;
} SpeedCurve;

typedef struct {
    u8 pad0[0x1A0];
    s32 held;
} Pad;

typedef struct {
    u8 pad0[0x20];
    vu0_q matrix[4];
    u8 pad60[0xA0 - 0x60];
    vu0_q position;
    u8 padB0[0x130 - 0xB0];
    vu0_q velocity;
    u8 pad140[0x370 - 0x140];
    s32 stateTimer;
    u8 pad374[0x1CA0 - 0x374];
    SpeedCurve curve;
    u8 pad1CC4[0x1CD0 - 0x1CC4];
    vu0_q startPosition;
    u8 pad1CE0[0x1D0C - 0x1CE0];
    u8 floating;
    u8 curveActive;
    u8 pad1D0E[2];
    f32 maxFallSpeed;
    u8 pad1D14[4];
    f32 jumpHeight;
    s16 takeoffFrame;
    u8 pad1D1E[2];
    f32 pendingSpeed;
    f32 appliedSpeed;
    u8 pad1D28[0x1D78 - 0x1D28];
    f32 jumpHeightMin;
    f32 jumpHeightMax;
    u8 pad1D80[8];
    s16 jumpHoldFrames;
    u8 pad1D8A[6];
    f32 gravity;
    u8 pad1D94[0x25C4 - 0x1D94];
    f32 timeScale;
    u8 pad25C8[4];
    s32 state;
    u8 pad25D0[0x2F00 - 0x25D0];
    Pad *pad;
    u8 pad2F04[0xC];
    s32 player;
} Hero;

extern f32 seconds_per_frame;
extern f32 seconds_per_frame_squared;
extern void hero_set_point_height(Hero *, vu0_q *, vu0_q *, f32);
extern void hero_apply_gravity(Hero *, vu0_q *, vu0_q *, f32);
extern f32 hero_get_point_height(Hero *, vu0_q *);
extern void hero_offset_up(Hero *, vu0_q *, vu0_q *, f32);
extern s32 coll_test_line(vu0_q *, vu0_q *, s32, s32, s32);
extern f32 math_approach(f32 *current, f32 target, f32 step);
extern s32 pad_button_remap_for_player(s32 button, s32 player);

/* The vector with the given z and w, and no x or y. */
static __inline__ vu0_q on_axis(vu0_q zw) {
    return pcpyld_asm(zw, vu0_pair_const_q(0, 0));
}

/* A vector turned by a matrix. */
static __inline__ void rotate(vu0_q *out, vu0_q v, const vu0_q *m) {
    *out = vu0_turn4(v, m);
}

/* The point of the hero's own space given by offset, in the world. */
static __inline__ void place_point(const Hero *hero, vu0_q *out, vu0_q offset) {
    vu0_q turned[1];

    *out = offset;
    rotate(&turned[0], *out, hero->matrix);
    *out = turned[0];
    *out = vu0_add_xyz(*out, hero->position);
}

/* Updates the hero's vertical speed: falling, jumping, the double jump's ceiling check and a keyed speed curve. */
void hero_update_vertical_speed(Hero *hero) {
    if (hero->state != 0x1B || hero->stateTimer >= 2) {
        if (hero->stateTimer < hero->takeoffFrame) {
            hero_set_point_height(hero, &hero->velocity, &hero->velocity, 0.0f);
            hero_apply_gravity(hero, &hero->velocity, &hero->velocity, seconds_per_frame_squared * (hero->timeScale * 48.0f));
        } else if (hero->floating) {
            hero_set_point_height(hero, &hero->velocity, &hero->velocity, 0.0f);
            hero_apply_gravity(hero, &hero->velocity, &hero->velocity, seconds_per_frame_squared * (hero->timeScale * 54.0f));
        } else {
            f32 up;

            hero_apply_gravity(hero, &hero->velocity, &hero->velocity, hero->gravity);
            up = hero_get_point_height(hero, &hero->velocity);
            up = up < -hero->maxFallSpeed ? -hero->maxFallSpeed : up;
            hero_set_point_height(hero, &hero->velocity, &hero->velocity, up);
        }
    }

    if (hero->state == 0xE) {
        vu0_q rise;
        vu0_q from;
        vu0_q to;
        f32 limit;
        f32 height;

        limit = seconds_per_frame * (hero->timeScale * 7.0f);
        rise = vu0_sub_xyz(hero->position, hero->startPosition);
        height = hero_get_point_height(hero, &rise);
        place_point(hero, &from, on_axis(vu0_pair_const_q(0x3F800000, 0)));
        place_point(hero, &to, on_axis(vu0_pair_const_q(0x402CCCCD, 0)));
        if (!coll_test_line(&from, &to, 2, 0, 0)) {
            if (2.8f < height) {
                limit *= 0.47f;
            } else if (2.2f < height) {
                limit *= 0.7f;
            }
        } else {
            if (2.1f < height) {
                limit *= 0.45f;
            } else if (1.7f < height) {
                limit *= 0.7f;
            }
        }
        if (hero->stateTimer < 7) {
            f32 up = hero_get_point_height(hero, &hero->velocity);

            if (up < limit) {
                math_approach(&up, limit, seconds_per_frame_squared * (hero->timeScale * 150.0f));
            }
            hero_set_point_height(hero, &hero->velocity, &hero->velocity, up);
        }
    } else {
        s32 still = 0;

        if (hero->pendingSpeed == 0.0f && hero->appliedSpeed == 0.0f) {
            still = 1;
        }
        if ((hero->pad->held & pad_button_remap_for_player(0x40, hero->player)) || still || hero->state == 0x12) {
            if (hero->jumpHeight < hero->jumpHeightMax && hero->jumpHoldFrames >= hero->stateTimer) {
                f32 height = hero->jumpHeight + (hero->jumpHeightMax - hero->jumpHeightMin) / (f32)hero->jumpHoldFrames;

                hero->jumpHeight = height > hero->jumpHeightMax ? hero->jumpHeightMax : height;
                hero->pendingSpeed += sqrt_asm((hero->jumpHeight + hero->jumpHeight) * hero->gravity) - hero->appliedSpeed - hero->pendingSpeed;
            }
        }
        if (hero->stateTimer >= hero->takeoffFrame) {
            if (0.0f < hero->pendingSpeed) {
                hero_offset_up(hero, &hero->velocity, &hero->velocity, hero->pendingSpeed);
                hero->appliedSpeed += hero->pendingSpeed;
                hero->pendingSpeed = 0.0f;
            }
        }
        if (hero->curveActive && hero->stateTimer >= hero->curve.start && hero->stateTimer < hero->curve.end) {
            SpeedCurve *curve = &hero->curve;

            curve->time = (s32)((f32)curve->time + hero->timeScale);
            while (curve->index == -1 || curve->time >= (curve->keys[curve->index].count * 5 + 2) / 6) {
                curve->index++;
                curve->time = 0;
                if (curve->keys[curve->index].speed != -999999.0f) {
                    curve->speed = curve->keys[curve->index].speed * seconds_per_frame_squared * hero->timeScale;
                }
            }
            if (curve->time > 0) {
                curve->speed += curve->keys[curve->index].step * seconds_per_frame_squared * hero->timeScale;
            }
            hero_offset_up(hero, &hero->velocity, &hero->velocity, curve->speed);
        }
    }
}
