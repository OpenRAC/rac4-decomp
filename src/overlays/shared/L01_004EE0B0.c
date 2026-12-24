/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"

typedef struct {
    u8 pad0[0x108];
    f32 f108;
    f32 f10C;
    u8 pad110[0x90];
    s32 f1A0;
} Pad;

typedef struct {
    u8 pad0[0x3BA];
    s16 f3BA;
    u8 pad3BC[0x2B44];
    Pad *f2F00;
} Hero;

typedef struct {
    u8 pad0[0x1F];
    u8 f1F;
    u8 pad20[0x22];
    u8 f42;
    u8 f43;
    u8 f44;
    u8 pad45[0x3CB];
    vu0_q f410;
    vu0_q f420;
} State;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
} Moby;

extern s32 D_0021E824;

extern s32 func_00453568(void *);
extern vu0_q func_004FE028(vu0_q, f32);
extern void func_L01_004EE028(Moby *, State *);

static __inline__ vu0_q max_x(vu0_q v, vu0_q x) {
    __asm__("vmaxx.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q min_x(vu0_q v, vu0_q x) {
    __asm__("vminix.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q max_y(vu0_q v, vu0_q x) {
    __asm__("vmaxx.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

static __inline__ vu0_q min_y(vu0_q v, vu0_q x) {
    __asm__("vminix.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Counts one press while the message is up, or takes it away. */
static __inline__ void answer(Moby *moby, State *state) {
    if (state->f43 == 0) {
        func_L01_004EE028(moby, state);
    } else if (state->f43 == 1) {
        state->f43++;
    }
}

/* Reads the player's stick and buttons for a vehicle: the way he steers in *way, what he presses in *buttons. With one
 * player a press has to be held for ten frames, or it asks for the message first. */
void func_L01_004EE0B0(Moby *moby, State *state, Hero *hero, vu0_q *way, s32 *buttons) {
    Pad *pad = hero->f2F00;
    vu0_q stick = vu0_zero_r();
    s32 held;

    if (hero->f3BA == 0) {
        if (D_0021E824 == 1 && state->f43 != 0) {
            qzero_r(way);
        } else {
            vu0_q turn;

            stick = vu0_set_x(stick, vu0_float_x(-pad->f108));
            stick = max_x(stick, vu0_const_x(0xBF800000));
            stick = min_x(stick, vu0_const_x(0x3F800000));
            stick = vu0_set_y(stick, vu0_float_x(-pad->f10C));
            stick = max_y(stick, vu0_const_x(0xBF800000));
            stick = min_y(stick, vu0_const_x(0x3F800000));
            turn = func_004FE028(stick, 1.0f);
            *way = vu0_add_xyz(vu0_scale_xyz(state->f410, vu0_float_x(vec_y(turn))), vu0_scale_xyz(state->f420, vu0_float_x(vec_x(turn))));
        }
        held = pad->f1A0 & 3;
        if (moby->f20 == 3) {
            *buttons = pad->f1A0 & 0x40;
            state->f42 = 0;
        } else if (held != 0) {
            if (D_0021E824 == 1 && state->f42 == 0xFF) {
                state->f1F = 2;
                if (pad->f1A0 & 0x40) {
                    answer(moby, state);
                }
            } else {
                *buttons = 0;
                if (state->f42 < 10) {
                    if (D_0021E824 == 1 && (pad->f1A0 & 0x40)) {
                        state->f1F = 2;
                        state->f42 = 0xFF;
                        answer(moby, state);
                    } else if (++state->f42 == 10) {
                        *buttons = (pad->f1A0 & 0x40) | held;
                    }
                } else {
                    *buttons = pad->f1A0 & 0x40;
                }
            }
        } else {
            *buttons = pad->f1A0 & 0x40;
            if (D_0021E824 == 1 && state->f42 != 0 && state->f42 < 10) {
                if (++state->f42 == 10) {
                    *buttons = (pad->f1A0 & 0x40) | state->f44;
                    state->f44 = 0;
                }
            } else if (state->f43 == 0) {
                state->f42 = 0;
            }
        }
        if (held != 0) {
            state->f44 = held;
        }
    } else {
        state->f44 = 0;
        func_00453568(&state->f43);
        if (state->f43 == 0) {
            state->f42 = 0;
        }
        qzero_r(way);
        *buttons = 0;
    }
}
