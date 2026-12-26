#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

s32 moby_is_crate(void *);

s32 wrench_can_hit_moby(void *arg0) {
    if (arg0 == NULL) {
        return 0;
    }
    if (moby_is_crate(arg0) != 0) {
        return (*(s16 *)((s8 *)(arg0) + (0xBC))) == 0x1F6;
    }
    return 1;
}
