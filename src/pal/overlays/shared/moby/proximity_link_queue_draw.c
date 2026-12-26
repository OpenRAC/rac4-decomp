/* cflags: -ffast-math */
#include "common.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

extern s32 D_L06_00222694;
extern PalObjectCallbackNode *D_L06_00222418;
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
        other = *(u8 **)((u8 *)(D_L06_00222694 + ((u32)index << 8)) + 0xAC);
        otherLevel = *(f32 *)(other + 4);
        level = *(f32 *)(vars + 4);
        if ((otherLevel > level ? otherLevel : level) < 0.995f) {
            callback_list_append_pal(&D_L06_00222418, proximity_link_draw_l06, moby);
        }
    }
}
