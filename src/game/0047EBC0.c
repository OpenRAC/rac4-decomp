#include "common.h"
#include "names/game.h"

void *local_hero_get(s32);

// Store value in the +0x31E0 word of the object `local_hero_get` returns, unless
// the object is missing, value is zero or its +0x25CC word is 0x66.
void func_0047EBC0(s32 index, s32 value) {
    u8 *object = local_hero_get(index);
    if (object != 0 && value != 0 && *(s32 *)(object + 0x25CC) != 0x66) {
        *(s32 *)(object + 0x31E0) = value;
    }
}
