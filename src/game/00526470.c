#include "common.h"
#include "pal/profile_001721E0.h"
extern Type4 D_00172160;

extern s32 D_0021DDB4;
typedef struct {
    s32 f0;
    s32 f4;
    u8 pad08[0x578];
} Stats;
extern Stats D_00354630;

/* Select the object status through the ordered state and lookup regions. */
s32 func_00526470(void *object)
{
    s32 selected = 0;

    if (D_00172160.f258 == 0)
        goto inspect_mode;
return_one:
    return 1;

inspect_mode:
    if (D_0021DDB4 == 0xF)
        goto return_one;

    if (object != NULL) {
        if (*(u8 *)((u8 *)object + 0x266D) != 0) {
            selected = 1;
            if (D_00172160.f1C >= 2) {
                u32 current = D_00172160.region20.words.f218;
                s32 limit = *(s32 *)((u8 *)&D_00172160 + 0x7F4);
                if (limit < (s32)(current - 0x7D0U)) {
                    if (D_00354630.f4 >= 1)
                        selected = 0;
                }
            }
        } else {
            u32 *descriptor = *(u32 **)((u8 *)object + 0x2F28);
            u32 current = D_00172160.region20.words.f218;
            u32 offset = *descriptor;
            u8 entry = D_00172160.f6C9[offset];
            s32 previous = *(s32 *)((u8 *)&D_00172160 + (entry << 2) + 0x7CC);
            current -= (u32)previous;
            selected = (s32)current < 0x5DD;
        }
    }
    return selected;
}
