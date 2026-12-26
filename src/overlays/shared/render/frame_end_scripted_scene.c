#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern s32 game_settings[];
extern s8 D_0023BE91[];
extern s32 level_frame_count;
extern void pad_update_all(void);
extern void scripted_scene_update_level(void);
extern void pads_rumble_update(void);
extern s32 sce_gs_sync_v(s32);

/* Ends a frame: when the frame timer is over budget and a flag is clear it runs two extra update
   calls, then updates rumble, waits for vertical sync and counts the frame. */
void frame_end_scripted_scene(void) {
    volatile s32 *timer_count = (volatile s32 *)0x10000800;
    s32 limit = game_settings[0] != 0 ? 0x2D00 : 0x2580;
    s32 count = *timer_count;

    if (limit < count && D_0023BE91[0] == 0) {
        pad_update_all();
        scripted_scene_update_level();
    }
    pads_rumble_update();
    sce_gs_sync_v(0);
    level_frame_count++;
}
