/* cflags: -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "vu0_fixed.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x108];
    f32 left_stick_x;
    f32 left_stick_y;
    u8 pad110[0x90];
    s32 buttons;
} Pad;

typedef struct {
    u8 pad0[0x3BA];
    s16 input_lock_timer;
    u8 pad3BC[0x2B44];
    Pad *pad;
} Hero;

typedef struct {
    u8 pad0[0x1F];
    u8 f1F;
    u8 pad20[0x22];
    u8 hold_frames;
    u8 freeze_timer;
    u8 held_buttons;
    u8 pad45[0x3CB];
    vu0_q right_axis;
    vu0_q forward_axis;
} State;

typedef struct {
    u8 pad0[0x20];
    u8 state;
} Moby;

extern s32 multiplayer_match_mode;

extern s32 timer_tick_byte(void *);
extern vu0_q vector_limit_length_xy(vu0_q, f32);
extern void walker_check_all_feet_down(Moby *, State *);

/* Raises the x lane to at least the given value. */
static __inline__ vu0_q max_x(vu0_q v, vu0_q x) {
    __asm__("vmaxx.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Lowers the x lane to at most the given value. */
static __inline__ vu0_q min_x(vu0_q v, vu0_q x) {
    __asm__("vminix.x %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Raises the y lane to at least the x lane of the given value. */
static __inline__ vu0_q max_y(vu0_q v, vu0_q x) {
    __asm__("vmaxx.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Lowers the y lane to at most the x lane of the given value. */
static __inline__ vu0_q min_y(vu0_q v, vu0_q x) {
    __asm__("vminix.y %0, %0, %1x" : "+j"(v) : "j"(x));
    return v;
}

/* Counts one press while the message is up, or takes it away. */
static __inline__ void answer(Moby *moby, State *state) {
    if (state->freeze_timer == 0) {
        walker_check_all_feet_down(moby, state);
    } else if (state->freeze_timer == 1) {
        state->freeze_timer++;
    }
}

/* Reads the player's stick and buttons for a walker: the way to steer in *way, the buttons to
   act on in *buttons. A press of the shoulder buttons must be held for ten frames. */
void walker_read_drive_input(Moby *moby, State *state, Hero *hero, vu0_q *way, s32 *buttons) {
    Pad *pad = hero->pad;
    vu0_q stick = vu0_zero_r();
    s32 held;

    if (hero->input_lock_timer == 0) {
        if (multiplayer_match_mode == 1 && state->freeze_timer != 0) {
            qzero_r(way);
        } else {
            vu0_q turn;

            stick = vu0_set_x(stick, vu0_float_x(-pad->left_stick_x));
            stick = max_x(stick, vu0_const_x(0xBF800000));
            stick = min_x(stick, vu0_const_x(0x3F800000));
            stick = vu0_set_y(stick, vu0_float_x(-pad->left_stick_y));
            stick = max_y(stick, vu0_const_x(0xBF800000));
            stick = min_y(stick, vu0_const_x(0x3F800000));
            turn = vector_limit_length_xy(stick, 1.0f);
            *way = vu0_add_xyz(vu0_scale_xyz(state->right_axis, vu0_float_x(vec_y(turn))), vu0_scale_xyz(state->forward_axis, vu0_float_x(vec_x(turn))));
        }
        held = pad->buttons & 3;
        if (moby->state == 3) {
            *buttons = pad->buttons & 0x40;
            state->hold_frames = 0;
        } else if (held != 0) {
            if (multiplayer_match_mode == 1 && state->hold_frames == 0xFF) {
                state->f1F = 2;
                if (pad->buttons & 0x40) {
                    answer(moby, state);
                }
            } else {
                *buttons = 0;
                if (state->hold_frames < 10) {
                    if (multiplayer_match_mode == 1 && (pad->buttons & 0x40)) {
                        state->f1F = 2;
                        state->hold_frames = 0xFF;
                        answer(moby, state);
                    } else if (++state->hold_frames == 10) {
                        *buttons = (pad->buttons & 0x40) | held;
                    }
                } else {
                    *buttons = pad->buttons & 0x40;
                }
            }
        } else {
            *buttons = pad->buttons & 0x40;
            if (multiplayer_match_mode == 1 && state->hold_frames != 0 && state->hold_frames < 10) {
                if (++state->hold_frames == 10) {
                    *buttons = (pad->buttons & 0x40) | state->held_buttons;
                    state->held_buttons = 0;
                }
            } else if (state->freeze_timer == 0) {
                state->hold_frames = 0;
            }
        }
        if (held != 0) {
            state->held_buttons = held;
        }
    } else {
        state->held_buttons = 0;
        timer_tick_byte(&state->freeze_timer);
        if (state->freeze_timer == 0) {
            state->hold_frames = 0;
        }
        qzero_r(way);
        *buttons = 0;
    }
}
