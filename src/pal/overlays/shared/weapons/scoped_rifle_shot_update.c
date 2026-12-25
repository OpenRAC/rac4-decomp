/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0000[0x266D];
    u8 f266D;
} Player;

typedef struct {
    u8 pad00[0x41];
    u8 power;
    s16 timer;
    u8 pad44[5];
    u8 f49;
    u8 pad4A;
    u8 f4B;
    f32 f4C;
    f32 f50;
    f32 f54;
    u8 pad58[4];
    f32 spin;
    f32 fade;
    Player *player;
} Shot;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Shot *shot;
    u8 padB0[0xBE - 0xB0];
    u8 fBE;
} Moby;

extern f32 func_00472F10(f32, f32);
extern void func_L01_00416CB0(Moby *);
extern vu0_q func_L01_00417C48(Moby *);
extern void func_00474368(Moby *, s32, s32);
extern s32 func_L01_00415C40(Moby *, vu0_q *);
extern f32 func_00454328(f32, f32);
extern void func_L01_004179C0(Moby *);
extern void func_L01_00418AE8(Moby *);
extern s32 timer_tick_short(s16 *);
extern void func_L01_00416AB8(Moby *, Moby *);
extern void func_0046C6B0(Moby *);

/* 1 the first time it is asked in a state. */
static __inline__ s32 state_begins(Moby *moby) {
    if ((moby->fBE ^ 1) & 1) {
        moby->fBE |= 1;
        return 1;
    }
    return 0;
}

/* Is a place outside the level's cube? */
static __inline__ s32 is_outside(vu0_q v) {
    return vec_x(v) < 2.0f || vec_x(v) > 1021.0f ||
        vec_y(v) < 2.0f || vec_y(v) > 1021.0f ||
        vec_z(v) < 2.0f || vec_z(v) > 1021.0f;
}

static __inline__ vu0_q max_x(vu0_q v, vu0_q x) {
    __asm__("vmaxx.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q max_y(vu0_q v, vu0_q x) {
    __asm__("vmaxx.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q max_z(vu0_q v, vu0_q x) {
    __asm__("vmaxx.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q min_x(vu0_q v, vu0_q x) {
    __asm__("vminix.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q min_y(vu0_q v, vu0_q x) {
    __asm__("vminix.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q min_z(vu0_q v, vu0_q x) {
    __asm__("vminix.z %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Updates a shot: moves it until it hits something, leaves the level or runs out of time, then lets it fade out. */
void scoped_rifle_shot_update(Moby *moby) {
    Shot *shot = moby->shot;
    vu0_q from;
    u8 outside;

    switch (moby->f20) {
    case 0:
        if (state_begins(moby)) {
            shot->f50 = func_00472F10(1.4f, 2.6f);
            shot->f54 = func_00472F10(-2.1f, -3.8999999f);
            if (shot->power) {
                shot->f50 *= 40.0f;
                shot->f54 *= 40.0f;
            }
            func_L01_00416CB0(moby);
        }
        from = func_L01_00417C48(moby);
        outside = is_outside(moby->position);
        if (outside) {
            moby->position = max_x(moby->position, vu0_const_x(0x40A00000));
            moby->position = max_y(moby->position, vu0_const_x(0x40A00000));
            moby->position = max_z(moby->position, vu0_const_x(0x40A00000));
            moby->position = min_x(moby->position, vu0_const_x(0x447E0000));
            moby->position = min_y(moby->position, vu0_float_lit(1016.0f));
            moby->position = min_z(moby->position, vu0_float_lit(1016.0f));
            func_00474368(moby, 2, -1);
            break;
        }
        if (func_L01_00415C40(moby, &from)) {
            func_00474368(moby, 1, -1);
        }
        shot->spin = func_00454328(shot->spin, 0.08377581f);
        func_L01_004179C0(moby);
        if (shot->power) {
            func_L01_00418AE8(moby);
        }
        if (timer_tick_short(&shot->timer)) {
            func_00474368(moby, 1, -1);
        }
        break;
    case 1:
        if (state_begins(moby)) {
            shot->timer = 25;
        }
        if (shot->player && shot->player->f266D && shot->f49 && !shot->f4B) {
            func_L01_00416AB8(moby, 0);
        }
        shot->fade = shot->timer / 25.0f;
        shot->f4C += 0.01f;
        shot->spin = func_00454328(shot->spin, 0.08377581f);
        func_L01_004179C0(moby);
        if (timer_tick_short(&shot->timer)) {
            func_00474368(moby, 2, -1);
        }
        break;
    case 2:
        func_0046C6B0(moby);
        break;
    }
}
