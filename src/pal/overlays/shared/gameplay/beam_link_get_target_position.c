/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"
typedef unsigned int QuadWord __attribute__((mode(TI)));
extern u32 moby_array;
QuadWord beam_link_get_target_position(void *arg0)
{
    u8 *owner = *(u8 **)((u8 *)arg0 + 0xAC);
    u32 index = *(u32 *)(owner + 0x68);
    u32 address = moby_array + (index << 8);
    return *(QuadWord *)(address + 0x10);
}
