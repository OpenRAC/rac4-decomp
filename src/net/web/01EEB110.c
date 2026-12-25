/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern const char D_0019BA30[];

/* Parses an "HTTP/1.x nnn" status line, stores the status code (600 if it is not a number) and
   returns the start of the next line, or 0. */
u8 *func_01EEB110(u8 *connection, u8 *text) {
    u8 *newline;

    if (libc_strncmp(text, D_0019BA30, 7) != 0) {
        return 0;
    }
    text += 9;
    if (is_decimal_digit((s8)*text) == 0) {
        *(s32 *)(connection + 0x869C) = 0x258;
        return 0;
    }
    *(s32 *)(connection + 0x869C) = func_0011EB90(text);
    newline = (u8 *)func_0011A700(text, 0xA);
    return newline != 0 ? newline + 1 : 0;
}
