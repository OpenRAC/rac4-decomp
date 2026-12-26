/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern void *hud_moby_get_pal(s32);
extern s32 mp_preview_model_random_frames[];

/* Writes four converted values, clearing the slot at index. */
void mp_preview_models_save_state(s32 index)
{
    s32 i;
    s32 *slot;
    void *obj;

    slot = mp_preview_model_random_frames;
    for (i = 0; i < 4; i++) {
        if (i != index) {
            obj = hud_moby_get_pal(i);
            if (obj != 0) {
                *slot = (s32)*(f32 *)((u8 *)obj + 0x44);
            }
        } else {
            *slot = 0;
        }
        slot++;
    }
}
