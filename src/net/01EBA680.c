/* cflags: @ee296 -O2 -G0 -fno-gcse */
#include "common.h"

extern s32 func_01EBC2E8(void *, void *, u16, u32);

typedef struct {
    u32 w;
} __attribute__((packed)) Pk4;

/* Clears the packet's slots in the row chosen by the packet's byte at 2, then calls func_01EBC2E8 on that entry; returns 2 for null. */
s32 func_01EBA680(u8 *arg0, s32 arg1, Pk4 *arg2) {
    Pk4 packet;
    s32 var_v0;
    s32 t;
    s32 t3;
    u32 k;
    u32 b;
    s32 i;
    u8 *entry;
    u16 r;

    i = arg1 & 0xFFFF;
    var_v0 = 2;
    if (arg0 != NULL) {
        t = *(s32 *)(arg0 + 0x188);
        packet = *arg2;
        r = *(u16 *)(arg0 + 0x1A4);
        if (t != 0) {
            b = *((u8 *)&packet + 2);
            entry = (u8 *)((((b << 1) + b) << 3) + t);
            t = *(s32 *)entry;
            if (*(void **)((r << 2) + t) != 0) {
                t3 = i << 2;
                k = 0;
                do {
                    if (*(void **)(t3 + t) == ((void **)(entry + 4))[k]) {
                        ((void **)(entry + 4))[k] = 0;
                    }
                    k += 1;
                } while (k < 3);
                if (*(void **)(t3 + t) != 0) {
                    *(void **)(t3 + t) = 0;
                    *(s32 *)(entry + 0x10) = *(s32 *)(entry + 0x10) - 1;
                }
                var_v0 = func_01EBC2E8(arg0, entry, r, k);
                if (var_v0 != 0) {
                    return var_v0;
                }
            }
        }
        var_v0 = 0;
    }
    return var_v0;
}
