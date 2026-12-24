/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u8 b[4]; } __attribute__((packed)) Pk4;

extern s32 func_01EBC2E8(u8 *, u8 *, u16);

/* Gives slot arg1 of the packet's entry its 0x50-byte record, unless it has one, and counts it. */
s32 func_01EBA5D0(u8 *arg0, s32 arg1, Pk4 *arg2) {
    Pk4 packet;
    s32 result;
    s32 table;
    void **items;
    u8 **slot;
    s32 i;
    s32 count;
    u8 *record;
    u8 *entry;
    u16 r;

    i = arg1 & 0xFFFF;
    result = 2;
    if (arg0 != NULL) {
        table = *(s32 *)(arg0 + 0x188);
        packet = *arg2;
        r = *(u16 *)(arg0 + 0x1A4);
        if (table != 0) {
            entry = (u8 *)(packet.b[2] * 0x18 + table);
            items = *(void ***)entry;
            if (items[r] != 0) {
                slot = (void *)((i << 2) + (s32)items);
                if (*slot == 0) {
                    count = *(s32 *)(entry + 0x10);
                    *slot = *(u8 **)(arg0 + 0x184) + i * 0x50;
                    *(s32 *)(entry + 0x10) = count + 1;
                    result = func_01EBC2E8(arg0, entry, r);
                    if (result != 0) {
                        return result;
                    }
                }
            }
        }
        result = 0;
    }
    return result;
}
