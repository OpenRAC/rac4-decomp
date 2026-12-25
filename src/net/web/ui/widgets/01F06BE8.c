/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"

extern long libc_strtol(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_01F06CD4(s8 arg0);

// Decodes one character of a string at *position, expanding '+' and '%' escapes, and advances *position.
s8 func_01F06BE8(s8 *text, s32 *position) {
    s32 end;
    long r;
    s8 c;

    if (text[*position] == '+') {
        *position = *position + 1;
        return ' ';
    }
    if (text[*position] == '%') {
        if (text[*position + 1] == '2' && text[*position + 2] == '2') {
            *position = *position + 2;
            return '"';
        }
        if (func_01F06CD4(text[*position + 1]) != 0) {
            r = libc_strtol((s32)(text + *position + 1), (s32)&end, 0x10);
            if (r < 0x100) {
                *position = end - (s32)text;
                return (s8)r;
            }
        }
    }
    c = text[*position];
    *position = *position + 1;
    return c;
}
