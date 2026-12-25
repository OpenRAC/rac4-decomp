#include "common.h"
#include "names/game.h"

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

/* Picks the client that decides a guber's controller: counts the heroes with a client, takes the
   one at the guber's UID hash modulo that count, and returns its client number. */
s32 guber_type7_elect_client(u32 *uid) {
    u32 value;
    u32 hash;
    u32 total;
    u32 pick;
    s32 found;
    s32 i;

    value = *uid;
    found = -1;
    total = 0;
    hash = value & 0xFFF;
    if ((value & 0xF0000000) != 0xF0000000) {
        hash += value >> 28;
    }

    for (i = 0; i < 10; i++) {
        if (D_3367B8[i] != 0) {
            total += is_valid(D_3367B8[i]);
        }
    }

    pick = hash % total;

    for (i = 0; i < 10; i++) {
        if (D_3367B8[i] != 0 && is_valid(D_3367B8[i])) {
            found++;
            if (found == (s32)pick) {
                break;
            }
        }
    }

    return D_3367B8[i]->f2F28->f0;
}
