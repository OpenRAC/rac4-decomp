#include "common.h"
#include "names/game.h"

extern void moby_pack_render_fields(void *arg0, u32 arg1, s32 arg2, s32 arg3, s32 arg4);
extern u16 *D_2213B0;

/* Sets the packed light word at +0x38 of a moby from the first entry of the light table, or to a
   default when there is no table. */
void moby_apply_default_light(void *moby) {
    u8 *light;
    u8 b;

    if (D_2213B0 == 0) {
        *(u64 *)((u8 *)moby + 0x38) = (u64)0x80808000 << 23;
        return;
    }
    light = (u8 *)D_2213B0 + *D_2213B0;
    b = light[0x4A];
    moby_pack_render_fields(moby, *(u32 *)(light + 0x40), b, b, 0);
}
