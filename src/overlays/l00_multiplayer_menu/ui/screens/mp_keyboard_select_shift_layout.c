#include "common.h"
#include "names/levels.h"

// Set +0x265 and +0x26C, clear +0x266, then call `mp_keyboard_update_key_labels`.

typedef struct MpKeyboard {
    char _p0[0x265];
    u8 caps_lock_on;
    u8 f266;
    char _p267[0x26C - 0x267];
    s32 shift_layer;
} MpKeyboard;

extern void mp_keyboard_update_key_labels(MpKeyboard *arg0);

/* Sets the key state bytes at +0x265 and +0x26C to 1, clears +0x266 and relabels the keys. */
void mp_keyboard_select_shift_layout(MpKeyboard *keyboard) {
    keyboard->caps_lock_on = keyboard->shift_layer = 1;
    keyboard->f266 = 0;
    mp_keyboard_update_key_labels(keyboard);
}
