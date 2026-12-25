#include "common.h"

s32 func_00497980(s32);
extern s32 D_002217B8;

/* Sets the player's controls-page state to 2 (closing) and plays menu sound 12. */
void func_004B9208(s32 player) {
    *(s32 *)((player * 0x10) + (u8 *)&D_002217B8) = 2;
    func_00497980(0xC);
}
