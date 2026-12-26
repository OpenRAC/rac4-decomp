#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void callback_lists_clear(void);
extern s32 shadow_blob_count;
extern s32 D_002211F0;
extern s32 D_002211F4;
extern s32 occlusion_fallback_mode;
extern s32 water_areas;
extern s32 water_area_boxes;
extern s32 water_area_count;
extern s32 D_00221E6C;
u8 D_0021EB34 = 0;
u8 D_0021EB40 = 0;
u8 D_0021EB50 = 0;

/* Calls `callback_lists_clear`, then clears a set of state words and flag bytes. */
void level_render_state_reset(void) {
    callback_lists_clear();
    shadow_blob_count = 0;
    D_002211F0 = 0;
    D_002211F4 = 0;
    D_0021EB34 = 0;
    D_0021EB40 = 0;
    D_0021EB50 = 0;
    occlusion_fallback_mode = 0;
    water_areas = 0;
    water_area_boxes = 0;
    water_area_count = 0;
    D_00221E6C = 0;
}
