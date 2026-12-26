/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern const char http_status_line_prefix[];

/* Parses an "HTTP/1.x nnn" status line, stores the status code (600 if it is not a number) and
   returns the start of the next line, or 0. */
u8 *http_parse_status_line(u8 *connection, u8 *text) {
    u8 *newline;

    if (libc_strncmp(text, http_status_line_prefix, 7) != 0) {
        return 0;
    }
    text += 9;
    if (is_decimal_digit((s8)*text) == 0) {
        *(s32 *)(connection + 0x869C) = 0x258;
        return 0;
    }
    *(s32 *)(connection + 0x869C) = libc_atoi(text);
    newline = (u8 *)libc_strchr(text, 0xA);
    return newline != 0 ? newline + 1 : 0;
}
