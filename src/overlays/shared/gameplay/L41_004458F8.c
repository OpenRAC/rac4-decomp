/* cflags: -Wuninitialized -mno-split-addresses */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from our PAL C in src/pal/overlays/l41_battledome_tower/gameplay/L41_004469F8.c, with the US names. */
#include "common.h"
#include "pal/l41_descriptor_state.h"
#include "names/level_41.h"

L41DescriptorObject *hill_moby_l41 = NULL;

/* Returns 144 when the tracked object exists and its state status is not negative, otherwise 0. */
s64 func_L41_004458F8(void)
{
    s32 value;

    if (hill_moby_l41 == NULL)
        return 0;
    value = 144;
    if (hill_moby_l41->state->status80 < 0)
        return 0;
    return value;
}

extern u8 D_L41_002226A8[];
extern s32 func_004535C0(void *context, const f32 *position, f32 radius, f32 value);
