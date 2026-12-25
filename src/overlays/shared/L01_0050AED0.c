#include "common.h"

typedef struct { s32 a[4]; } Type9;
extern Type9 D_00222758[];
extern void func_L01_0050AF48(void *arg0, s32 arg1, s32 arg2, s32 arg3);

// Picks an entry of a local copy of the D_00222758 table by mode (or field 0x69 when mode is -1) and passes it to func_L01_0050AF48.
void func_L01_0050AED0(u8 *moby, s32 mode) {
    Type9 states;
    u32 index;
    u32 selected;
    selected = moby[0x69];
    if (mode != -1)
        selected = mode;
    states = D_00222758[0];
    index = selected - 1;
    if (index < 4)
        func_L01_0050AF48(moby, states.a[index], mode, 0);
}
