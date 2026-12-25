#include "common.h"

extern void func_L00_00741760(void *, s32, s32);

typedef struct {
    u8 pad0[0x265];
    u8 f265;
    u8 pad266[0x1E];
    u8 f284[0xC8];
    s32 f34C;
    s32 f350;
} Text46030;

/* Appends one byte to the edit text and returns 1. Returns 0 when the field is full, a two-byte
   character would not fit, or a space would start the text or repeat. */
s32 func_L00_00746030(Text46030 *arg0, u8 ch) {
    u8 *buf;
    u64 prev;

    buf = arg0->f284;
    prev = 0;
    if (!(arg0->f34C < arg0->f350)) {
        return 0;
    }
    if (!(arg0->f34C < arg0->f350 - 1)) {
        if (ch & 0x80) {
            return 0;
        }
    }
    if (arg0->f34C > 0) {
        s64 byte = buf[arg0->f34C - 1];
        prev = (u64)byte >> 7;
    }
    if (ch != 0x20) {
        goto append;
    }
    if (arg0->f34C == 0) {
        goto check;
    }
    if (buf[arg0->f34C - 1] != ch) {
        goto append;
    }
check:
    if (prev != 0) {
        goto append;
    }
    return 0;
append:
    buf[arg0->f34C] = (u8)ch;
    buf[arg0->f34C + 1] = 0;
    arg0->f34C = arg0->f34C + 1;
    func_L00_00741760(arg0, 0, arg0->f265);
    return 1;
}
