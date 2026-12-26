#include "common.h"
#include "names/levels.h"
/* Zeroes the flag bytes and counters of an object, including the words at +0x428, +0xF94 and
   +0x1B00. */
void mp_game_reset(void *object) {
    (*(s8 *)((u8 *)(object) + 0)) = 0;
    (*(s8 *)((u8 *)(object) + 1)) = 0;
    (*(s8 *)((u8 *)(object) + 2)) = 0;
    (*(s8 *)((u8 *)(object) + 3)) = 0;
    (*(s8 *)((u8 *)(object) + 4)) = 0;
    (*(s8 *)((u8 *)(object) + 5)) = 0;
    (*(s32 *)((u8 *)(object) + 8)) = 0;
    (*(s32 *)((u8 *)(object) + 0xC)) = 0;
    (*(s8 *)((u8 *)(object) + 0x10)) = 0;
    (*(s8 *)((u8 *)(object) + 0x11)) = 0;
    (*(s8 *)((u8 *)(object) + 0x12)) = 0;
    (*(s8 *)((u8 *)(object) + 0x13)) = 0;
    (*(s32 *)((u8 *)(object) + 0x14)) = 0;
    (*(s32 *)((u8 *)(object) + 0x18)) = 0;
    (*(s8 *)((u8 *)(object) + 0x20)) = 0;
    (*(s32 *)((u8 *)(object) + 0x428)) = 0;
    (*(s32 *)((u8 *)(object) + 0xF94)) = 0;
    (*(s32 *)((u8 *)(object) + 0x1B00)) = 0;
}
