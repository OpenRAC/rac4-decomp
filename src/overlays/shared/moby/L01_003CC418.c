/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct StationScreenVars {
    char pad0[0x800];
    s32 f800;
} StationScreenVars;

typedef struct Outer {
    char pad0[0xAC];
    StationScreenVars *inner;
} Outer;

extern Outer *D_0021EBD0[];
#define D_0021EBD0 (D_0021EBD0[0])

/* Returns the word at +0x800 in the pvars of the moby at D_0021EBD0. */
s32 func_L01_003CC418(void) {
    return D_0021EBD0->inner->f800;
}
