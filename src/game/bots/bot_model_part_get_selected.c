
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad00[0x11];
    u8 flags11[11];
    u8 flags1C[8];
    u8 values24[2];
    u8 values26[2];
} InterfaceState;

extern InterfaceState D_00171B80;


extern u8 cheat_values[];

/* Returns the first or second selection (index 0 or 1) from the block at D_00171B80, or the
   override byte plus 4 when the override is nonzero. */
u32 bot_model_part_get_selected(u32 index)
{
    u32 override = cheat_values[0];
    if (override) {
        return override + 4;
    }
    if (index < 2) {
        return D_00171B80.values26[index];
    }
    return 0;
}
