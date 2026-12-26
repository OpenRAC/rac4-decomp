/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/core.h"

typedef struct {
    u32 f0 : 1;
    u32 f1 : 1;
    u32 f2 : 1;
    u32 f3 : 1;
} Type1;

typedef struct {
    u8 pad0[4];
    u8 key_code;
    u8 pad5[3];
    u16 f8;
    u16 modifiers;
    u16 action;
} UsbKeyEvent;

extern u32 usb_keyboard_lookup_char(u32 key, Type1 flags, void *table, s32 count);

/* Turns a key event into a character: packs shift, caps lock, num lock and AltGr for the table
   lookup. Keys pressed with left Alt, or missing from the table, keep the raw code with bit 31
   set; repeats also set bit 29. */
u32 usb_keyboard_event_to_char(UsbKeyEvent *event, void *table, s32 table_count) {
    Type1 flags;
    u32 flag_bits;
    u32 key_code;
    u32 character;

    flags.f0 = (event->modifiers & 0x22) != 0;
    flags.f1 = (event->f8 >> 1) & 1;
    flags.f3 = (event->modifiers >> 6) & 1;
    flags.f2 = event->f8 & 1;
    key_code = event->key_code;
    flag_bits = 0;
    if (event->action == 3) {
        flag_bits = 0x20000000;
    }
    if (event->modifiers & 4) {
        return key_code | flag_bits | 0x80000000;
    }
    character = usb_keyboard_lookup_char(key_code, flags, table, table_count);
    if (character == 0) {
        character = key_code;
        flag_bits |= 0x80000000;
    }
    return character | flag_bits;
}
