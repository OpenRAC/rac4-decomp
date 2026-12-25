#include "common.h"
#include "names/level_00.h"
extern void *mp_session;

/* Clears the byte at 0x2F4C of the block at 0x68 and puts the word at 0x18 of the argument in its 0x2F50. */
void func_L00_0077C5A8(void *arg0) {
    void *temp_v1;

    temp_v1 = (*(void **)((u8 *)mp_session + 0x68));
    (*(s8 *)((u8 *)(temp_v1) + 0x2F4C)) = 0;
    (*(s32 *)((u8 *)(temp_v1) + 0x2F50)) = (s32) (*(s32 *)((u8 *)(arg0) + 0x18));
}
