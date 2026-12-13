/* PAL SCES_532.85 near miss. BYTES 0/292 after relocation masking. Interface or input assumptions under review.
 * The exact C expects exactly 16 uppercase hexadecimal digits. The caller at 0x00157CC8 passes the text following an option prefix. Its length is not established by that call.
 * Reproduce with python3 tools/check_func.py --version pal func_00157B30 nonmatching/pal/core/func_00157B30.c --diff
 */
#include "common.h"
typedef struct {
    s32 pad[2], flag, x, y;
    u8 rest[159], bit, gap[9], mode;
} State;
extern State D_00171DB8;
extern s32 D_0021DEF4, D_0021DB28, D_0021DB2C;
/* The input must consist of exactly 16 uppercase hex digits and a trailing NUL. */
void func_00157B30(const u8 *p) {
    union {
        s64 n;
        s32 low;
        u16 h[4];
        u8 b[8];
    } v;
    u8 *q = v.b;
    s32 mode, bit, f, x, y, flag;
    while (*p) {
        s32 a = -1, b = -1;
        if (*p >= '0' && *p <= '9')
            a = *p - '0';
        else if (*p >= 'A' && *p <= 'F')
            a = *p - ('A' - 10);
        if (p[1] >= '0' && p[1] <= '9')
            b = p[1] - '0';
        else if (p[1] >= 'A' && p[1] <= 'F')
            b = p[1] - ('A' - 10);
        p += 2;
        *q++ = ((u32)a << 4) + b;
    }
    bit = v.low & 1;
    f = (s32)(v.n >> 1) & 1;
    flag = (s32)(v.n >> 2) & 1;
    x = (s32)(v.n >> 3) & 2047;
    y = (s32)(v.n >> 14) & 2047;
    mode = (s32)(v.n >> 25) & 7;
    D_0021DEF4 = f;
    D_00171DB8.bit = bit;
    D_00171DB8.flag = flag;
    D_00171DB8.x = x;
    D_00171DB8.y = y;
    D_00171DB8.mode = mode;
    D_0021DB28 = v.h[2];
    D_0021DB2C = v.h[3];
}
