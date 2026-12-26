/* cflags: -G0 */
/* C adapted from rac3-decomp func_003A30D8 (NTSC-U func_003A2F98, commit 403f30a9) */
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad0[0x100];
    f32 analog[16];
    f32 analog_mirrored[16];
    u8 pad180[0x20];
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
    u8 pad1DC[0x34C - 0x1DC];
    s32 queue_index;
    s32 queue_count;
    s32 queued_buttons[7];
    s32 queued_digital_buttons[7];
    f32 queued_analog[7][16];
} Pad;

/* Clears a pad's button state, queued input frames and analog values. */
void pad_reset_input(Pad *pad) {
    s32 i, j, k, n;

    for (i = 0; i < pad->queue_count; i++) {
        k = (pad->queue_index - i + 7) % 7;
        pad->queued_buttons[k] = 0;
        pad->queued_digital_buttons[k] = 0;
        for (j = 15; j >= 0; j--) pad->queued_analog[k][j] = 0.0f;
    }
    pad->digital_buttons = 0;
    pad->buttons = 0;
    pad->pressed = 0;
    pad->released = 0;
    pad->no_buttons = 1;
    pad->no_directions = 1;
    pad->digital_pressed = 0;
    pad->digital_released = 0;
    pad->unmasked_buttons = 0;
    pad->unmasked_pressed = 0;
    pad->unmasked_released = 0;
    pad->left_stick_active = 0;
    for (n = 0; n < 16; n++) {
        pad->analog[n] = 0.0f;
        pad->analog_mirrored[n] = 0.0f;
    }
}
