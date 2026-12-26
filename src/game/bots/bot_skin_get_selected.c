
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


/* Returns byte index (0 or 1) of the pair at +0x24 of the block at D_00171B80, or 0. */
u32 bot_skin_get_selected(u32 index)
{
    if (index < 2) {
        return D_00171B80.values24[index];
    }
    return 0;
}
