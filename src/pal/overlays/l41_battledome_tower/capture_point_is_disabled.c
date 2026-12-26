/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

extern s32 is_multiplayer[];
extern void *match_rules[];

/* Native guarded flag predicate; preserves signed-byte and halfword loads. */

s32 capture_point_is_disabled(void *arg0) {
    void *temp_v1;

    if (is_multiplayer[0] == 1) {
        temp_v1 = match_rules[0];
        if (((*(s8 *)((s8 *)(temp_v1) + (9))) != 0) && ((*(s8 *)((s8 *)(temp_v1) + (0x23))) != 0)) {
            if ((*(s32 *)((s8 *)((*(void **)((s8 *)(arg0) + (0xAC)))) + (4))) == 0xA) {
                return (*(u16 *)((s8 *)(arg0) + (0x34))) & 1;
            }
            return 1;
        }
    }
    return (*(u16 *)((s8 *)(arg0) + (0x34))) & 1;
}
