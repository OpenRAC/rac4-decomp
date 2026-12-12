#include "common.h"
typedef struct O { char _p0[0x20]; u8 f20; char _p21[0xBC - 0x21]; s16 fBC; } O;
extern O *D_0039D230[];
extern s32 D_0039D298[];

// Whether table entry arg0 can be reused: nothing recorded in it, no object, an object in
// state 0xFE or 0xFD, or an object whose type is neither 0x20AB nor 0x20E3.
s32 func_L01_0047ED50(s32 arg0) {
    O *o = D_0039D230[arg0];
    if (D_0039D298[arg0] == 0) {
        return 1;
    }
    if (o == NULL || o->f20 == 0xFE || o->f20 == 0xFD) {
        return 1;
    }
    if (o->fBC != 0x20AB && o->fBC != 0x20E3) {
        return 1;
    }
    return 0;
}
