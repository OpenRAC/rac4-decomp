#include "common.h"

typedef struct {
    u8 pad0[0x460];
    s32 f460;
    u8 pad464[0x470 - 0x464];
} Ent;
extern u8 D_229C80[];

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(u8 *, s32, s32, s32, s32);
    u8 pad40[0xC];
    s32 (*f4C)(u8 *);
} Vt;

static inline s32 past_height(u8 *p) {
    f32 limit = *(f32 *)(p + 0x2E0);
    f32 height = *(f32 *)(p + 0xA8);

    /* do-while(0): keeps the constant's load after both field loads, as retail has it. */
    do {
        limit += 0.4f;
    } while (0);
    if (!(height > limit)) {
        return 0;
    }
    return 1;
}

/* In state 0x11, once above the height, clears the local entry and switches the object to state 6. */
s32 func_0053C800(u8 *arg0) {
    if (*(s32 *)(arg0 + 0x25D4) == 0x11) {
        u8 above = past_height(arg0);

        if (above) {
            if (arg0[0x266D] != 0) {
                ((Ent *)((*(Vt **)(arg0 + 0x14))->f4C(arg0) * 0x470 + (u32)D_229C80))->f460 = 0;
            }
            (*(Vt **)(arg0 + 0x14))->f3C(arg0, 6, 1, 0, 1);
            return 1;
        }
    }
    return 0;
}
