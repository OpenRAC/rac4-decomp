/* cflags: -Wuninitialized -mno-split-addresses */
/* C from the PAL source src/pal/overlays/l41_battledome_tower/gameplay/L41_004469F8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "pal/l41_descriptor_state.h"
#include "names/level_41.h"
#include "names/levels.h"

L41DescriptorObject *hill_moby_l41 = NULL;


/* Returns the value at pvars+0x68 of the active hill moby (its current color), or 0 when there
   is none. */
s32 hill_get_color(void)
{
    if (hill_moby_l41 == NULL)
        return 0;
    return hill_moby_l41->state->value68;
}
extern u8 D_L41_002226A8[];
extern s32 func_004535C0(void *context, const f32 *position, f32 radius, f32 value);

/* Returns 144 when the active hill moby has a valid cuboid index, otherwise 0. */
s64 func_L41_004458F8(void)
{
    s32 result;
    if (hill_moby_l41 == NULL)
        return 0;
    result = 144;
    if (hill_moby_l41->state->status80 < 0)
        return 0;
    return result;
}
