#include "common.h"
#include "names/levels.h"

typedef struct Obj {
    char pad0[0x20];
    u8 state;
} Obj;

/* Returns 1 when the moby's state is neither 1 nor 2. */
s32 jump_pad_is_active(Obj *moby) {
    return (u32)(moby->state - 1) >= 2;
}
