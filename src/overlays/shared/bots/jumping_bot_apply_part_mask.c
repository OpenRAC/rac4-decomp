#include "common.h"
#include "names/levels.h"

/* Sets the halfword at moby+0x74 to 42 when the byte at vars+0x501 is set, else to 21. */
void jumping_bot_apply_part_mask(u8 *moby)
{
    const u8 *vars = *(const u8 *const *)(moby + 0xAC);
    *(u16 *)(moby + 0x74) = 0;
    if (vars[0x501] != 0)
        *(u16 *)(moby + 0x74) = 42;
    else
        *(u16 *)(moby + 0x74) = 21;
}
