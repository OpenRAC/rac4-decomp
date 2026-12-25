/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0xC];
    u16 fC;
    u16 fE;
} Item;

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    u8 pad20[0xF0];
} Entry;

typedef struct {
    u8 pad0[0x40];
    s32 f40;
    u8 pad44[0x38];
    void *f7C;
    void *f80;
    s32 f84;
    Entry e[4];
} Type1;

typedef struct {
    u16 f0;
    u16 f2;
    Item items[1];
} Out;

extern Type1 usb_input_state;
extern s32 usb_keyboard_event_to_char(Item *, void *, s32);

/* Converts the press and repeat events in 'events' to characters for open keyboard 'handle':
   chars[0] receives the count and chars[1..5] the values. Returns 0 or an error code. */
s32 usb_keyboard_events_to_chars(s32 handle, Out *events, s32 *chars) {
    s32 status;
    s32 i;
    s32 char_count;
    Entry *keyboard;

    char_count = 0;
    handle--;
    if (handle > usb_input_state.f40 || handle < 0 || events == NULL || chars == NULL) {
        return 0x80000004;
    }
    *chars = 0;
    keyboard = &usb_input_state.e[handle];
    switch (keyboard->f1C) {
    case 4:
        status = 1;
        break;
    case 1:
    case 2:
        status = 0x8000000F;
        break;
    case 6:
        status = 0x80000006;
        break;
    default:
        status = 0x80000000;
        break;
    }
    if (status != 1) {
        return status;
    }
    if (events->f0 & 0x8000) {
        return 0x8000000E;
    }
    for (i = 0; i < events->f2; i++) {
        switch (events->items[i].fC) {
        case 1:
        case 3:
            if (char_count >= 5) {
                return 0x8000000D;
            }
            chars[char_count + 1] = usb_keyboard_event_to_char(&events->items[i], usb_input_state.f7C, usb_input_state.f84);
            char_count++;
            break;
        case 2:
            break;
        }
    }
    *chars = char_count;
    return 0;
}
