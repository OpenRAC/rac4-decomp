#include "common.h"
#include "names/level_06.h"
#include "names/levels.h"

extern s32 moby_path_mover_is_at_end(u8 *);
extern s32 moby_array;

/* Returns 1 when the time limit has run out or the linked path mover has reached its end. */
s32 score_objective_is_over(void *moby)
{
    u8 *vars = *(u8 **)((u8 *)moby + 0xAC);
    if (*(s16 *)(vars + 0x8C) != -1 && *(s16 *)(vars + 0x8E) == 0)
        return 1;
    return moby_path_mover_is_at_end((u8 *)(moby_array + (*(s32 *)(vars + 0x6C) << 8))) != 0;
}
