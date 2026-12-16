/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"

/* Queue release events for entries absent from the incoming byte list. */
s32 func_00153330__pal(u8 *arg0, u8 *arg1)
{
    s32 n = *(s32 *)(arg0 + 0x100);
    u8 *chars = arg1 + 0x14;
    s32 length = *(s16 *)(arg1 + 0x10);
    s32 i = 0;
    s32 ret = 0;
    if (n > 0) {
        s32 one = 1;
        u8 *ent = arg0 + 0x28;
        u8 *tbl = arg0 + 0x104;
        for (; i < *(s32 *)(arg0 + 0x100); i++, tbl++) {
            u8 c = *tbl;
            s32 found;
            s32 j = 0;

            if (length > 0) {
                do {
                    if (c == chars[j]) {
                        found = 1;
                        goto searched;
                    }
                    j++;
                } while (j < length);
            }
            found = 0;
        searched:
            if (found) {
                continue;
            }
            {
                u8 *hdr = arg0 + 0x24;
                u8 *e;
                s32 idx;
                s32 v;
                s32 event = 2;
                s32 k;
                u8 old;
                u8 m;
                idx = *(u16 *)(hdr + 2);
                k = (c >> 3) + 0xE0;
                old = *(u8 *)(arg0 + k);
                m = one << (c & 7);
                *(u8 *)(arg0 + k) = old & ~m;
                if (*(u16 *)(hdr + 2) >= 10) {
                    ret = 0x8000000D;
                    continue;
                }
                v = *(s32 *)arg1;
                *(s32 *)(ent + (idx << 4)) = v;
                e = hdr + (idx << 4);
                ret = 0;
                *(s16 *)(e + 8) = c;
                *(s16 *)(e + 0xC) = *(u8 *)(arg1 + 0xA);
                *(s16 *)(e + 0xE) = *(u8 *)(arg1 + 0xB);
                *(s16 *)(e + 0x10) = event;
                *(u16 *)(hdr + 2) = *(u16 *)(hdr + 2) + 1;
            }
        }
    }
    return ret;
}
