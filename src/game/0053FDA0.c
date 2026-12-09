#include "common.h"

typedef struct {
    s32 f0;
    u32 f4;
} Type2;

typedef struct {
    u8 pad0[0x25CC];
    s32 f25CC;
    u8 pad25D0[0x958];
    Type2 *f2F28;
} Type1;

typedef struct {
    u8 v;
} Type3;

extern Type1 *D_3367B8[];

static inline u8 is_valid(Type1 *obj) {
    Type3 ret;
    ret.v = 0;
    if (obj->f25CC != 0x9B && obj->f2F28 != 0) {
        ret.v = obj->f2F28->f4 != 0;
    }
    return ret.v;
}

/* Select a valid entry from D_3367B8 using a hash of *arg0 modulo the active count and return its f2F28->f0. */
s32 func_0053FDA0(u32 *arg0) {
    u32 id;
    u32 hash;
    u32 total;
    u32 target;
    s32 found;
    s32 i;

    id = *arg0;
    found = -1;
    total = 0;
    hash = id & 0xFFF;
    if ((id & 0xF0000000) != 0xF0000000) {
        hash += id >> 28;
    }

    for (i = 0; i < 10; i++) {
        if (D_3367B8[i] != 0) {
            total += is_valid(D_3367B8[i]);
        }
    }

    target = hash % total;

    for (i = 0; i < 10; i++) {
        if (D_3367B8[i] != 0 && is_valid(D_3367B8[i])) {
            found++;
            if (found == (s32)target) {
                break;
            }
        }
    }

    return D_3367B8[i]->f2F28->f0;
}
