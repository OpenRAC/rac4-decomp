#include "common.h"

typedef struct Obj {
    char pad0[0x20];
    u8 state;
} Obj;

/* Returns 1 when the moby's state is neither 1 nor 2. */
s32 func_L01_004B1358(Obj *moby) {
    return (u32)(moby->state - 1) >= 2;
}
