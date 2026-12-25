#include "common.h"

typedef struct Obj {
    char pad0[0x20];
    u8 f20;
} Obj;

/* Returns 1 when the object is in state 2. */
s32 func_L01_00490378(Obj *moby) {
    return moby->f20 == 2;
}
