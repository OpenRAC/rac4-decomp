/* cflags: @ee29 @eeas -O2 -G0 */
#include "common.h"

/* Writes a length at *arg0: one byte below 0x80, else a 0x80|count byte and the big-endian bytes. */
void func_L00_00535F10(u8 **arg0, s32 arg1) {
    u8 *p = *arg0;
    s32 i;
    s32 l;

    if (arg1 <= 127) {
        *(p++) = (u8)arg1;
    } else {
        l = arg1;
        for (i = 0; l > 0; i++) {
            l >>= 8;
        }
        *(p++) = i | 0x80;
        l = i;
        while (i-- > 0) {
            p[i] = arg1 & 0xff;
            arg1 >>= 8;
        }
        p += l;
    }
    *arg0 = p;
}
