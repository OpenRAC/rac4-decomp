/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004E1CB8 (src/levels/39_multiplayer_menu/L39_004E1CB8.c, GPL-3.0), the same code in both games. */

extern void ERR_put_error(s32, s32, s32, s32, s32);
/* Decodes size bytes of hex IV at the cursor and advances it. Returns 0 and records an error on
   a bad digit. */
s32 pem_decode_iv(u8 **cursor, u8 *iv, s32 size) {
    u8 *p;
    s32 i;
    s32 digit;
    u8 *q;
    s32 len;
    u8 t;
    p = *cursor;
    for (i = 0; i < size; i++) {
        iv[i] = 0;
    }
    len = size * 2;
    for (i = 0; i < len; i++) {
        if ((u8)(*p - '0') < 10) {
            digit = *p - '0';
        } else if ((u8)(*p - 'A') < 6) {
            digit = *p - 'A' + 10;
        } else if ((u8)(*p - 'a') < 6) {
            digit = *p - 'a' + 10;
        } else {
            ERR_put_error(9, 0x65, 0x67, 0, 0);
            return 0;
        }
        p++;
        q = &iv[i / 2];
        t = *q;
        if (i % 2 == 0) {
            *q = t | (digit << 4);
        } else {
            *q = t | digit;
        }
    }
    *cursor = p;
    return 1;
}
