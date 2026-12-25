#include "common.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

extern s32 libc_strlen(s8 *);
extern void charset_setup_mp(void);
extern s32 ucs2_to_charset_char_mp(u8);

// text conversion
void func_L00_005C29E0(u8 *dst, s8 *src, s32 max) {
    s32 i;
    s32 j;
    s32 n;
    s32 len;
    s32 w;
    u8 lo;
    u8 hi;

    i = 0;
    len = libc_strlen(src);
    n = (len < max) ? len : max;
    charset_setup_mp();
    for (j = 0; j < n; j++) {
        if (*src >= 0) {
            if (i < max) {
                dst[i++] = *(u8 *)src;
            }
        } else {
            w = ucs2_to_charset_char_mp(*(u8 *)src);
            lo = w;
            hi = w >> 8;
            if (i < max) {
                dst[i++] = hi;
                if (i < max) {
                    dst[i++] = lo;
                }
            }
        }
        src++;
    }
    if (i < max) {
        dst[i] = 0;
    }
}
