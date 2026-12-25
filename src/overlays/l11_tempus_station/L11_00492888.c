#include "common.h"

typedef struct Moby {
    u8 pad0[0xB8];
    struct Moby *owner;
    s16 kind;
} Moby;

/* Whether an object is of kind 0x2052 or belongs to one of kind 0x2038. */
s32 func_L11_00492888(Moby *moby) {
    if (moby->kind == 0x2052) {
        return 1;
    }
    if (moby->owner != NULL && moby->owner->kind == 0x2038) {
        return 1;
    }
    return 0;
}
