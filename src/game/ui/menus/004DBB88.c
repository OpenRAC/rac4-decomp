#include "common.h"

extern void func_00497980(s32);
extern void func_004DCB80(void);

extern s32 D_322FC8_[];
#define D_322FC8 (D_322FC8_[0])

/* Puts the player's model viewer screen into state 1, which makes its update leave it, plays a
   sound and clears the menu models. */
void func_004DBB88(s32 player) {
    *(s32 *)((u8 *)&D_322FC8 + (player * 0x168)) = 1;
    func_00497980(6);
    func_004DCB80();
}
