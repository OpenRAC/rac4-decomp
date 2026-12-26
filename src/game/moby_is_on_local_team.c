#include "common.h"
#include "names/game.h"

void *local_hero_get();

/* Returns 1 when the object's byte at 0x2E4 equals the word at 0x2F14 of `local_hero_get`'s result and its type field at 0xBC is 0x2075, otherwise 0. */
s32 moby_is_on_local_team(s32 arg0, void *moby) {
    s32 matches;
    void *hero;
    u32 hero_word;
    s32 moby_byte;

    matches = 0;
    if (moby == NULL) {
        return 0;
    }
    hero = local_hero_get();
    if (hero == NULL) {
        return 0;
    }
    hero_word = *(u32 *)((u8 *)hero + 0x2F14);
    if (*(s16 *)((u8 *)moby + 0xBC) == 0x2075) {
        moby_byte = *(u8 *)(*(u8 **)((u8 *)moby + 0xAC) + 0x2E4);
        matches = moby_byte == hero_word;
    }
    return matches;
}
