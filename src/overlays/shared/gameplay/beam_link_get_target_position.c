#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern void *moby_array_short;

/* Copy the 16 bytes of the record the object's member selects. */
u128 beam_link_get_target_position(void *arg0) {
    void *entry = *(void **)((u8 *)arg0 + 0xAC);
    u8 *base = (u8 *)moby_array_short + ((*(s32 *)((u8 *)entry + 0x68)) << 8);

    return *(u128 *)(base + 0x10);
}
