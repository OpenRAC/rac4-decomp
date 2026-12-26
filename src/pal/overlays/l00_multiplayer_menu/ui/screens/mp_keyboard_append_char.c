#include "common.h"
#include "names/pal/levels.h"

extern void func_L00_00741760(void *, s32, s32);

typedef struct {
    u8 pad0[0x265];
    u8 mode;
    u8 pad266[0x1E];
    u8 text[0xC8];
    s32 length;
    s32 capacity;
} TextEntry;

/* Appends one byte to the edit text and returns 1. Returns 0 when the field is full, a two-byte
   character would not fit, or a space would start the text or repeat. */
s32 mp_keyboard_append_char(TextEntry *arg0, u8 ch) {
    u8 *buf;
    u64 prev;

    buf = arg0->text;
    prev = 0;
    if (!(arg0->length < arg0->capacity)) {
        return 0;
    }
    if (!(arg0->length < arg0->capacity - 1)) {
        if (ch & 0x80) {
            return 0;
        }
    }
    if (arg0->length > 0) {
        s64 byte = buf[arg0->length - 1];
        prev = (u64)byte >> 7;
    }
    if (ch != 0x20) {
        goto append;
    }
    if (arg0->length == 0) {
        goto check;
    }
    if (buf[arg0->length - 1] != ch) {
        goto append;
    }
check:
    if (prev != 0) {
        goto append;
    }
    return 0;
append:
    buf[arg0->length] = (u8)ch;
    buf[arg0->length + 1] = 0;
    arg0->length = arg0->length + 1;
    func_L00_00741760(arg0, 0, arg0->mode);
    return 1;
}
