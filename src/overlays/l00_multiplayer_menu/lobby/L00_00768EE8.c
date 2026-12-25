#include "common.h"
#include "names/level_00.h"

extern u8 *mp_session;

/* Clears the byte at 0xA8 of the block at 0x3C and puts the word at 0x18 of the argument in its 0xAC. */
void func_L00_00768EE8(u8 *object) {
    u8 *block = *(u8 **)(mp_session + 0x3C);

    block[0xA8] = 0;
    *(s32 *)(block + 0xAC) = *(s32 *)(object + 0x18);
}
