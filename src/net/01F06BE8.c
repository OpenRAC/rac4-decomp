/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

extern long func_00126718(s32 arg0, s32 arg1, s32 arg2);
extern s32 func_01F06CD4(s8 arg0);

// Decodes one character of a string at *arg1, expanding '+' and '%' escapes, and advances *arg1.
s8 func_01F06BE8(s8 *arg0, s32 *arg1) {
    s32 end;
    long r;
    s8 c;

    if (arg0[*arg1] == '+') {
        *arg1 = *arg1 + 1;
        return ' ';
    }
    if (arg0[*arg1] == '%') {
        if (arg0[*arg1 + 1] == '2' && arg0[*arg1 + 2] == '2') {
            *arg1 = *arg1 + 2;
            return '"';
        }
        if (func_01F06CD4(arg0[*arg1 + 1]) != 0) {
            r = func_00126718((s32)(arg0 + *arg1 + 1), (s32)&end, 0x10);
            if (r < 0x100) {
                *arg1 = end - (s32)arg0;
                return (s8)r;
            }
        }
    }
    c = arg0[*arg1];
    *arg1 = *arg1 + 1;
    return c;
}
