
#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad00[0x11];
    u8 flags11[11];
    u8 flags1C[8];
    u8 values24[2];
    u8 values26[2];
} InterfaceState;

extern InterfaceState D_00171B80;


/* Returns whether option index (under 8) in the bytes at +0x1C of the block at D_00171B80 is
   set. */
s32 bot_model_part_is_unlocked(u32 index)
{
    if (index < 8) {
        return D_00171B80.flags1C[index] != 0;
    }
    return 0;
}
