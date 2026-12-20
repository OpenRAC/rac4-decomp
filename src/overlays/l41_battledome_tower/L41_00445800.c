/* cflags: -Wuninitialized -mno-split-addresses */
/* C from the PAL source src/pal/overlays/l41_battledome_tower/L41_004469F8.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "pal/l41_descriptor_state.h"

L41DescriptorObject *D_L41_00221960 = NULL;


s32 func_L41_00445800(void)
{
    if (D_L41_00221960 == NULL)
        return 0;
    return D_L41_00221960->state->value68;
}
extern u8 D_L41_002226A8[];
extern s32 func_004535C0(void *context, const f32 *position, f32 radius, f32 value);

s64 func_L41_004458F8(void)
{
    s32 result;
    if (D_L41_00221960 == NULL)
        return 0;
    result = 144;
    if (D_L41_00221960->state->status80 < 0)
        return 0;
    return result;
}
