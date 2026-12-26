/* cflags: -ffast-math */
#include "common.h"
#include "names/game.h"
#include "names/level_06.h"
#include "names/levels.h"
typedef struct D_00222398_t D_00222398_t;

extern s32 moby_array;
extern D_00222398_t *D_00222398;
extern void proximity_link_draw_l06(void *);

/* Register an update when both linked records are below the threshold. */
void proximity_link_queue_draw(u8 *moby)
{
    u8 *vars = *(u8 **)(moby + 0xAC);
    s32 index = *(s32 *)(vars + 0x10);
    u8 *other;
    f32 level;
    f32 otherLevel;

    if (index != -1) {
        other = *(u8 **)((u8 *)(moby_array + ((u32)index << 8)) + 0xAC);
        otherLevel = *(f32 *)(other + 4);
        level = *(f32 *)(vars + 4);
        if ((otherLevel > level ? otherLevel : level) < 0.995f) {
            callback_list_append(&D_00222398, proximity_link_draw_l06, moby);
        }
    }
}
