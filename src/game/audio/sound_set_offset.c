#include "common.h"
#include "names/game.h"

/* Looks up an object by id and, if found, flags it and copies a 16-byte value into it. */
extern void *sound_from_handle(s16);
typedef int u128 __attribute__((mode(TI)));

/* Sets the 16-byte offset of the voice behind a handle and marks it with flag 0x40. Always
   returns 1. */
s32 sound_set_offset(s16 handle, u128 *offset) {
    u8 *voice;

    voice = sound_from_handle(handle);
    if (voice != NULL) {
        *(s32 *)(voice + 0x54) = *(s32 *)(voice + 0x54) | 0x40;
        *(u128 *)(voice + 0x30) = *offset;
    }
    return 1;
}
