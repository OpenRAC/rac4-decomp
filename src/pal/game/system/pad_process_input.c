/* cflags: @divpad -mvu0-use-vf0-vf5 -ffast-math */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x100];
    f32 analog[16];
    f32 analog_mirrored[16];
    u8 pad180[0xE];
    s16 history_index;
    s32 history_count;
    u8 pad194[0xC];
    s32 buttons;
    s32 pressed;
    s32 released;
    s32 previous_buttons;
    s32 digital_buttons;
    s32 digital_pressed;
    s32 digital_released;
    s32 digital_previous;
    s32 unmasked_buttons;
    s32 unmasked_pressed;
    s32 unmasked_released;
    s32 input_lock;
    s32 no_buttons;
    s32 no_directions;
    s32 left_stick_active;
    u8 pad1DC[4];
    s32 pressed_history[30];
    f32 stick_angle_history[30];
    f32 stick_magnitude_history[30];
    s32 f348;
    s32 queue_index;
    s32 queue_count;
    s32 queued_buttons[7];
    s32 queued_digital_buttons[7];
    f32 queued_analog[7][16];
    u8 pad54C;
    u8 repeat_delay;
    u8 repeat_interval;
    u8 repeat_timer;
    u8 pad550[0x18];
    s32 delay_frames;
} Pad;

extern s32 game_state;
extern u8 D_0021DEB8;
extern struct {
    s32 value;
} pad_input_mask_one_shot;
extern f32 math_atan2_pal(f32, f32);
extern f32 angle_distance(f32, f32);

static __inline__ s32 lesser(s32 value, s32 limit) {
    return value > limit ? limit : value;
}

static __inline__ f32 size_of(vu0_q v) {
    vu0_q saved[2];
    return vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(v, v)), saved));
}

static __inline__ vu0_q set_xy(vu0_q v, vu0_q x, vu0_q y) {
    v = vu0_set_x(v, x);
    v = vu0_set_y(v, y);
    return v;
}

/* Turns a raw pad packet into input state: buttons, dead-zoned sticks and pressure values, delayed by a set number of frames,
 * with pressed and released edges, a flag (0x10000) for a flick of the left stick and button auto-repeat. A mirror setting
 * turns both sticks left to right. stick is read before it is set, as on the disc: only its z and w are left, and nothing
 * uses them. */
void pad_process_input(Pad *pad, u8 *raw, s32 length) {
    vu0_q stick;
    s32 i, n, j, v, b;
    f32 magnitude, angle;
    u8 c, r;
    s32 q;
    s32 b2;

    pad->queued_buttons[pad->queue_index] = ((raw[2] << 8) | raw[3]) ^ 0xFFFF;
    pad->queued_digital_buttons[pad->queue_index] = pad->queued_buttons[pad->queue_index];
    for (i = 0; i < 16; i++) {
        pad->queued_analog[pad->queue_index][i] = 0.0f;
    }
    if (length >= 8) {
        f32 range = 76.0f;

        for (i = 0; i < 4; i++) {
            v = raw[i + 4] - 0x7F;
            if (v < 0) {
                v = -v;
            }
            if (v >= 0x30) {
                pad->queued_analog[pad->queue_index][i] = (v - 0x30) / range;
                pad->queued_analog[pad->queue_index][i] = pad->queued_analog[pad->queue_index][i] > 1.0f ? 1.0f : pad->queued_analog[pad->queue_index][i];
                if (raw[i + 4] < 0x7F) {
                    pad->queued_analog[pad->queue_index][i] = -pad->queued_analog[pad->queue_index][i];
                }
            }
        }
    }
    if (length >= 0x14) {
        for (i = 4; i < 16; i++) {
            pad->queued_analog[pad->queue_index][i] = raw[i + 4] * 0.003921569f;
        }
    }
    if ((&D_0021DEB8)[1]) {
        pad->queued_analog[pad->queue_index][2] = -pad->queued_analog[pad->queue_index][2];
        pad->queued_analog[pad->queue_index][0] = -pad->queued_analog[pad->queue_index][0];
    }
    if (game_state == 7) {
        if (pad->queued_analog[pad->queue_index][2] < 0.0f) {
            pad->queued_buttons[pad->queue_index] |= 0x8000;
        }
        if (pad->queued_analog[pad->queue_index][2] > 0.0f) {
            pad->queued_buttons[pad->queue_index] |= 0x2000;
        }
        if (pad->queued_analog[pad->queue_index][3] < 0.0f) {
            pad->queued_buttons[pad->queue_index] |= 0x1000;
        }
        if (pad->queued_analog[pad->queue_index][3] > 0.0f) {
            pad->queued_buttons[pad->queue_index] |= 0x4000;
        }
    }
    if (pad->queue_count >= pad->delay_frames) {
        j = (pad->queue_index - pad->delay_frames + 7) % 7;
        pad->buttons = pad->queued_buttons[j];
        pad->digital_buttons = pad->queued_digital_buttons[j];
        for (i = 0; i < 16; i++) {
            pad->analog[i] = pad->queued_analog[(pad->queue_index - pad->delay_frames + 7) % 7][i];
        }
    } else {
        pad->buttons = pad->previous_buttons;
        pad->digital_buttons = pad->digital_previous;
    }
    pad->queue_index = (pad->queue_index + 1) % 7;
    pad->queue_count = lesser(pad->queue_count + 1, pad->delay_frames);
    for (i = 0; i < 16; i++) {
        pad->analog_mirrored[i] = pad->analog[i];
    }
    if (pad->analog[2] != 0.0f || pad->analog[3] != 0.0f) {
        pad->left_stick_active = 1;
    } else {
        pad->left_stick_active = 0;
    }
    if (pad->analog[2] < 0.0f) {
        pad->buttons |= 0x8000;
    }
    if (pad->analog[2] > 0.0f) {
        pad->buttons |= 0x2000;
    }
    if (pad->analog[3] < 0.0f) {
        pad->buttons |= 0x1000;
    }
    if (pad->analog[3] > 0.0f) {
        pad->buttons |= 0x4000;
    }
    b = pad->buttons;
    pad->pressed = ~pad->previous_buttons & b;
    pad->no_directions = (b & 0xF000) == 0;
    pad->no_buttons = b == 0;
    pad->released = ~b & pad->previous_buttons;
    pad->digital_pressed = ~pad->previous_buttons & pad->digital_buttons;
    pad->digital_released = ~b & pad->digital_previous;
    pad->unmasked_pressed = ~pad->previous_buttons & b;
    pad->unmasked_released = ~b & pad->previous_buttons;
    pad->unmasked_buttons = b;
    pad->f348 = b;
    if ((&D_0021DEB8)[1]) {
        pad->analog_mirrored[2] = -pad->analog_mirrored[2];
        pad->analog_mirrored[0] = -pad->analog_mirrored[0];
    }
    if (pad->input_lock == 1) {
        pad->buttons &= ~0x5030;
        pad->pressed &= ~0x5030;
        pad->released &= ~0x5030;
        pad->analog[0] = 0.0f;
        pad->analog[1] = 0.0f;
        if (pad_input_mask_one_shot.value != 0) {
            pad->input_lock = 0;
        }
    }
    if (pad->input_lock == 2) {
        pad->buttons &= 0x900;
        pad->pressed &= 0x900;
        pad->released &= 0x900;
        pad->digital_buttons &= 0x900;
        pad->no_directions = 1;
        pad->analog[2] = 0.0f;
        pad->analog[3] = 0.0f;
        if (pad_input_mask_one_shot.value != 0) {
            pad->input_lock = 0;
        }
    }
    stick = set_xy(stick, vu0_load_x(pad->analog[2]), vu0_load_x(pad->analog[3]));
    magnitude = size_of(stick);
    angle = math_atan2_pal(vec_x(stick), vec_y(stick));
    pad->stick_magnitude_history[pad->history_index] = magnitude;
    pad->stick_angle_history[pad->history_index] = angle;
    if (magnitude > 0.9f) {
        for (q = 1; q < 3; q++) {
            j = (pad->history_index - q + 30) % 30;
            if (pad->stick_magnitude_history[j] > 0.9f) {
                break;
            }
            if (pad->stick_magnitude_history[j] < 0.25f) {
                pad->pressed |= 0x10000;
                break;
            }
        }
        if (!(pad->pressed & 0x10000)) {
            for (n = 1; n < 4; n++) {
                if (angle_distance(pad->stick_angle_history[(pad->history_index - n + 30) % 30], angle) > 0.959931076f) {
                    pad->pressed |= 0x10000;
                    break;
                }
            }
        }
    }
    if (game_state != -1) {
        pad->pressed_history[pad->history_index] = pad->pressed;
        pad->history_index = (pad->history_index + 1) % 30;
        pad->history_count = pad->history_count + 1 > 30 ? 30 : pad->history_count + 1;
    }
    r = pad->repeat_interval;
    if (r) {
        b2 = pad->buttons;
        if (b2 != 0 && b2 == pad->previous_buttons) {
            c = --pad->repeat_timer;
            if (c == 0 || c == 0xFF) {
                pad->repeat_timer = r;
                pad->pressed = b2;
            }
        } else {
            pad->repeat_timer = pad->repeat_delay;
        }
    }
}
