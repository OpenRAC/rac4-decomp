#include "common.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x30];
    s32 input_moby_index;
    s32 input_group_index;
} ProgressMoverVars;

typedef struct {
    u8 pad0[0xAC];
    ProgressMoverVars *pvars;
} Moby;

extern u8 *moby_array;
extern s16 *moby_group_lists[];
s32 moby_group_last_index = 0;

extern f32 moby_get_progress(void *arg0);

/* Averages the `moby_get_progress` value of moby unk30 and the mean over the `moby_group_lists`[unk34] id list; -1.0f means none, 0 if both absent. */
f32 progress_mover_get_input_progress(Moby *arg0)
{
    ProgressMoverVars *vars = arg0->pvars;
    f32 first = -1.0f;
    f32 second = -1.0f;
    s16 *entry;
    s32 count;
    f32 value;
    u8 *moby;

    if (vars->input_moby_index != -1) {
        first = moby_get_progress(moby_array + (vars->input_moby_index << 8));
    }
    if (vars->input_group_index != -1) {
        second = 0.0f;
        count = 0;
        entry = moby_group_lists[vars->input_group_index];
        while ((vars->input_group_index & 0xFF) != 0xFF && vars->input_group_index <= moby_group_last_index && entry != NULL &&
               (entry[-1] >= 0 || entry == moby_group_lists[vars->input_group_index])) {
            moby = moby_array + ((*entry & 0x7FFF) << 8);
            if (moby == NULL) {
                break;
            }
            value = moby_get_progress(moby);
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
