/* cflags: @ee29 */
#include "common.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
extern u32 hill_glow_color;
void hill_apply_glow_color(void *object)
{
    u8 *state=*(u8 **)((u8 *)object+0xAC);
    u32 value=hill_glow_color|0x1F000000U;
    *(u32 *)(state+0x6C)=value;
    *(u32 *)(state+0x68)=value;
}
