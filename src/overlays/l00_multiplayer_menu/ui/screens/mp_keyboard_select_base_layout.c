#include "common.h"
#include "names/levels.h"

// Clear +0x265, +0x266 and +0x26C, then call `mp_keyboard_update_key_labels`.

typedef struct MpKeyboard {
    char _p0[0x265];
    u8 caps_lock_on;
    u8 f266;
    char _p267[0x26C - 0x267];
    s32 shift_layer;
} MpKeyboard;

extern void mp_keyboard_update_key_labels(MpKeyboard *arg0);

/* Clears the key state at +0x265, +0x266 and +0x26C and relabels the keys. */
void mp_keyboard_select_base_layout(MpKeyboard *keyboard) {
    keyboard->shift_layer = 0;
    keyboard->caps_lock_on = 0;
    keyboard->f266 = 0;
    mp_keyboard_update_key_labels(keyboard);
}
