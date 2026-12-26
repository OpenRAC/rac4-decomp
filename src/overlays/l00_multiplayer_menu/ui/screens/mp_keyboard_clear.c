#include "common.h"
#include "names/core.h"
#include "names/levels.h"

typedef struct {
    char _p0[0x44];
    s32 (*get_hint)(void *);
} WidgetVtable;

typedef struct {
    char _p0[0x58];
    WidgetVtable *vtable;
} Widget;

typedef struct {
    char _p0[0xAC];
    s32 fAC;
    Widget *keys[0x60];
    s32 selected;
    char _p234[0x265 - 0x234];
    u8 caps_lock_on;
    u8 f266;
    u8 f267;
    char _p268[0x26C - 0x268];
    s32 shift_layer;
    char _p270[0x274 - 0x270];
    s16 f274;
    char _p276[0x284 - 0x276];
    u8 text[0xC8];
    s32 length;
} MpKeyboard;

extern void libc_memset(void *, s32, s32);
extern void mp_keyboard_update_key_labels(MpKeyboard *);
extern s32 mp_screen_set_selection(MpKeyboard *, s32, s32);
extern void mp_screen_set_hint(MpKeyboard *, u32);

/* Clears the keyboard: resets the shift and mode state, refreshes the keys and the highlighted
   key's prompt, and empties the edit text. */
void mp_keyboard_clear(MpKeyboard *keyboard) {
    s32 selected;
    Widget *key;

    keyboard->caps_lock_on = 0;
    keyboard->f267 = 0;
    keyboard->f274 = 0;
    keyboard->f266 = 1;
    keyboard->shift_layer = 1;
    mp_keyboard_update_key_labels(keyboard);
    mp_screen_set_selection(keyboard, -1, 0);
    selected = keyboard->selected;
    if (selected != -1) {
        key = keyboard->keys[selected];
        mp_screen_set_hint(keyboard, key->vtable->get_hint(key));
    } else {
        mp_screen_set_hint(keyboard, -1);
    }
    libc_memset(keyboard->text, 0, 0xC8);
    keyboard->length = 0;
}
