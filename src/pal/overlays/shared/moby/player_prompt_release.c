#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    s32 owner;
    u8 pad04[4];
    s32 f8;
    u8 pad0C[0x10];
} PromptSlot;

extern PromptSlot D_L01_003B6FB8[];

/* Clear the pool slot when its owner matches the supplied key. */
s32 player_prompt_release(s32 index, s32 key)
{
    PromptSlot *slot = &D_L01_003B6FB8[index];

    if (slot->owner == key) {
        slot->f8 = 0;
        slot->owner = 0;
        return 1;
    }
    return 0;
}
