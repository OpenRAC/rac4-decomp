/* cflags: -O2 -G8 -fopt-stack -mno-check-zero-division */
#include "common.h"

/* US port of the matched PAL object-list removal routine. */
typedef struct { s16 v[24]; } RemovalEntry;
extern s32 D_002641A0[];
extern RemovalEntry D_002645E0[];
extern s32 D_00221440;
extern u8 *D_002213F4;
s32 func_0046D498(s32 idx, u8 *obj) {
    RemovalEntry *e;
    s32 key;
    s32 i;
    if (*(RemovalEntry **)((u8 *)((RemovalEntry * *)&D_002641A0) + idx * 4) == 0) {
        return 0;
    }
    e = (RemovalEntry *)((u8 *)((RemovalEntry *)&D_002645E0) + (idx - D_00221440) * 48);
    key = (obj - D_002213F4) >> 8;
    for (i = 0; i < 24; i++) {
        if ((e->v[i] & 0x7FFF) == key) {
            obj[33] = 0xFF;
            if (e->v[i] & 0x8000) {
                if (i == 0) {
                    *(RemovalEntry **)((u8 *)((RemovalEntry * *)&D_002641A0) + idx * 4) = 0;
                } else {
                    e->v[i - 1] |= 0x8000;
                }
            } else {
                for (; i < 23; i++) {
                    e->v[i] = e->v[i + 1];
                }
            }
            return 1;
        }
    }
    return 0;
}

