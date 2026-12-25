#include "common.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad0[0x30];
    s32 unk30;
    s32 unk34;
} Type1;

typedef struct {
    u8 pad0[0xAC];
    Type1 *unkAC;
} Type2;

extern u8 *moby_array;
extern s16 *moby_group_lists[];
s32 D_00222E60 = 0;

extern f32 func_L01_004DB7F8(void *arg0);

/* Averages the func_L01_004DB7F8 value of moby unk30 and the mean over the `moby_group_lists`[unk34] id list; -1.0f means none, 0 if both absent. */
f32 func_L01_004DB850(Type2 *arg0)
{
    Type1 *vars = arg0->unkAC;
    f32 first = -1.0f;
    f32 second = -1.0f;
    s16 *entry;
    s32 count;
    f32 value;
    u8 *moby;

    if (vars->unk30 != -1) {
        first = func_L01_004DB7F8(moby_array + (vars->unk30 << 8));
    }
    if (vars->unk34 != -1) {
        second = 0.0f;
        count = 0;
        entry = moby_group_lists[vars->unk34];
        while ((vars->unk34 & 0xFF) != 0xFF && vars->unk34 <= D_00222E60 && entry != NULL &&
               (entry[-1] >= 0 || entry == moby_group_lists[vars->unk34])) {
            moby = moby_array + ((*entry & 0x7FFF) << 8);
            if (moby == NULL) {
                break;
            }
            value = func_L01_004DB7F8(moby);
            if (value != -1.0f) {
                second += value;
                count++;
            }
            entry++;
        }
        if (count != 0) {
            second /= count;
        } else {
            second = -1.0f;
        }
    }
    if (first != -1.0f && second != -1.0f) {
        return (first + second) * 0.5f;
    }
    if (first != -1.0f) {
        return first;
    }
    if (second != -1.0f) {
        return second;
    }
    return 0.0f;
}
