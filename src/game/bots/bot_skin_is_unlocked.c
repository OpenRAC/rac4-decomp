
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


/* Returns whether flag index (under 11) in the bytes at +0x11 of the block at D_00171B80 is set. */
s32 bot_skin_is_unlocked(u32 index)
{
    if (index < 11) {
        return D_00171B80.flags11[index] != 0;
    }
    return 0;
}
