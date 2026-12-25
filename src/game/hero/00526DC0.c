#include "common.h"

typedef struct {
    u8 pad0[0xE0];
    s32 fE0[0x40];
} Type1;
extern u8 D_00171D3D[];
extern s32 D_0021EE54;
extern Type1 D_1DFD70[];
extern s32 D_21DA48;

/* Tells whether the hero's player has already seen the help message with this bit number.
   Returns nonzero also when messages are off or the hero is not local. */
s32 func_00526DC0(u8 *hero, s32 message) {
    s32 word;
    s32 bit;
    s32 player;

    if (hero[0x266D] != 0) {
        if (D_00171D3D[0] == 0) {
            return 1;
        }
        if (D_0021EE54 == 0) {
            word = message / 32;
            bit = message - (word << 5);
            player = (*(s32 (**)(u8 *))(*(u8 **)(hero + 0x14) + 0x4C))(hero);
            return D_1DFD70[(&D_21DA48)[player]].fE0[word] & (1 << bit);
        }
    }
    return 1;
}
