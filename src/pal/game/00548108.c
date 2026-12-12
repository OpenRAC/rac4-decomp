#include "common.h"
#include "pal/mask_state.h"

typedef struct {
    u8 pad00[0x418];
    s16 f418[20];
    s16 f440[20];
    u8 pad468[0x50];
    u8 f4B8[20];
    f32 f4CC[20];
    u8 pad51C[0x50];
    s16 f56C[10];
} Stats;

extern Stats D_00354630;

/* Compute the indexed score for the active mode. */
s32 func_00548108(s32 index)
{
    s32 mode = D_L00_0021E070[0x1A9];
    s32 bonus;
    s32 difference;
    s32 points;

    if (mode != 0) {
        bonus = D_00354630.f4B8[index] * 10;
        difference = D_00354630.f418[index] - D_00354630.f440[index];
        points = (s32)D_00354630.f4CC[index];
        if (mode == 3) {
            difference = 0;
        }
        return (s32)((u32)difference + (u32)bonus + (u32)points);
    }
    return D_00354630.f56C[index];
}
