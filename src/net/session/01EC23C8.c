/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    u16 key;
    u16 pad;
    s32 f4;
    s32 f8;
    s32 fC;
} Req;

typedef struct {
    s32 w0;
    Req slots[16];
    u32 count;
} Tbl;

extern Tbl D_1B6898[];

/* Adds the request to the first free slot of the table unless its key is already there; returns 0, 2 or 0xD301. */
s32 func_01EC23C8(Req *p, s32 *out) {
    s32 free;
    s32 i;
    u16 k;
    u32 n;
    Req *s;

    free = 16;
    if (p->f4 == 0) {
        return 2;
    }
    if (p->f8 == 0) {
        return 2;
    }
    if (out == 0) {
        return 2;
    }
    if (p->key == 0) {
        return 2;
    }
    if (D_1B6898[0].count >= 16) {
        return 0xD301;
    }
    for (i = 0; i < 16; i++) {
        k = D_1B6898[0].slots[i].key;
        if (p->key == k) {
            return 0xD301;
        }
        if (k == 0) {
            if (free == 16) {
                free = i;
            }
        }
    }
    if (free != 16) {
        s = &D_1B6898[0].slots[free];
        *s = *p;
        n = D_1B6898[0].count;
        *out = D_1B6898[0].w0;
        D_1B6898[0].count = n + 1;
        return 0;
    }
    return 0xD301;
}
