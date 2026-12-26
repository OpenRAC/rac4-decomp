/* cflags:  */
#include "common.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x265];
    u8 mode;
    u8 pad266[0x284 - 0x266];
    u8 text[0xC8];
    s32 length;
    s32 capacity;
} TextEntry;

extern void mp_keyboard_update_shift_state(TextEntry *, s32, u8);

/* Appends one byte to the edit text and returns 1. Returns 0 when the field is full, a two-byte
   character would not fit, or a space would start the text or repeat. */
s32 mp_keyboard_append_char(TextEntry *entry, u8 ch)
{
    u8 *text = entry->text;
    u64 after_lead_byte = 0;

    if (entry->length >= entry->capacity) {
        return 0;
    }
    if (entry->length >= entry->capacity - 1 && (ch & 0x80)) {
        return 0;
    }
    if (entry->length > 0) {
        u64 previous = text[entry->length - 1];
        after_lead_byte = previous >> 7;
    }
    if (ch == ' ' && (entry->length == 0 || text[entry->length - 1] == ch) && !after_lead_byte) {
        return 0;
    }
    text[entry->length] = ch;
    text[entry->length + 1] = 0;
    entry->length++;
    mp_keyboard_update_shift_state(entry, 0, entry->mode);
    return 1;
}
