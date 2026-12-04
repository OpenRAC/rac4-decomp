/* cflags: -fno-cse-skip-blocks -fno-cse-follow-jumps */
/* PAL SCES_532.85 near miss.
 * BYTES 4/192 (2 words differ). The adjacent length and capacity loads at +0x14 and +0x18 are reversed.
 * The prior attempt built at 188 bytes. The file flags preserve the second length load, and the wide byte
 * value preserves dsrl. The call relocation to canonical func_L00_00741760 matches L00 00745F90.
 * Run python3 tools/check_func.py --version pal func_L00_00746030
 * nonmatching/pal/l00_multiplayer_menu/func_L00_00746030.c --diff.
 */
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

// Append one byte to the text buffer at +0x284, rejecting a redundant space.
s32 func_L00_00746030(Text46030 *arg0, s32 ch) {
    u8 *buf;
    s32 len;
    s32 cap;
    u64 prev;

    buf = arg0->f284;
    len = arg0->f34C;
    cap = arg0->f350;
    ch &= 0xFF;
    prev = 0;
    if (!(len < cap)) {
        return 0;
    }
    if (!(len < cap - 1)) {
        if (ch & 0x80) {
            return 0;
        }
        len = *(s32 *)((u8 *)arg0 + 0x34C);
    }
    if (len > 0) {
        s64 byte = buf[len - 1];
        prev = (u64)byte >> 7;
    }
    if (ch != 0x20) {
        goto append;
    }
    if (len == 0) {
        goto check;
    }
    if (buf[len - 1] != ch) {
        goto append;
    }
check:
    if (prev != 0) {
        goto append;
    }
    return 0;
append:
    buf[len] = (u8)ch;
    buf[arg0->f34C + 1] = 0;
    arg0->f34C = arg0->f34C + 1;
    func_L00_00741760(arg0, 0, arg0->f265);
    return 1;
}
