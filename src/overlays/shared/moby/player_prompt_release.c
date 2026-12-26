/* cflags: */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/shared/moby/player_prompt_release.c, with the US names. */
#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    s32 owner;
    u8 pad04[4];
    s32 f8;
    u8 pad0C[0x10];
} PromptSlot;

extern PromptSlot player_prompt_slots_l01[];

/* Clear the pool slot when its owner matches the supplied key. */
s32 player_prompt_release(s32 index, s32 key)
{
    PromptSlot *slot = &player_prompt_slots_l01[index];

    if (slot->owner == key) {
        slot->f8 = 0;
        slot->owner = 0;
        return 1;
    }
    return 0;
}
