#include "common.h"
#include "pal/profile_001721E0.h"
#include "names/pal/game_data.h"

extern s32 D_0021DE3C;
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad08[0x578];
} Stats;
extern Stats match_stats;

/* Select the object status through the ordered state and lookup regions. */
s32 func_00527668(void *object)
{
    s32 selected = 0;

    if (D_001721E0.f258 == 0)
        goto inspect_mode;
return_one:
    return 1;

inspect_mode:
    if (D_0021DE3C == 0xF)
        goto return_one;

    if (object != NULL) {
        if (*(u8 *)((u8 *)object + 0x266D) != 0) {
            selected = 1;
            if (D_001721E0.f1C >= 2) {
                u32 current = D_001721E0.region20.words.f218;
                s32 limit = *(s32 *)((u8 *)&D_001721E0 + 0x7F4);
                if (limit < (s32)(current - 0x7D0U)) {
                    if (match_stats.f4 >= 1)
                        selected = 0;
                }
            }
        } else {
            u32 *descriptor = *(u32 **)((u8 *)object + 0x2F28);
            u32 current = D_001721E0.region20.words.f218;
            u32 offset = *descriptor;
            u8 entry = D_001721E0.f6C9[offset];
            s32 previous = *(s32 *)((u8 *)&D_001721E0 + (entry << 2) + 0x7CC);
            current -= (u32)previous;
            selected = (s32)current < 0x5DD;
        }
    }
    return selected;
}
