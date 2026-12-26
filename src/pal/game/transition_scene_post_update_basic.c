/* cflags: -Wa,-G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    u8 pad0[0x74];
    s32 x74;
    u8 pad78[8];
    s16 x80;
} Hud;

typedef struct {
    u8 on;
    u8 done;
} HudFlags;

extern Hud level_load_state;
extern HudFlags transition_scene_finished_flags;
extern void transition_scene_free_mobys(void);
extern s32 transition_scene_get_end_count(void);
extern void pending_tip_show(void);
extern void screen_fade_update(s32, s32, s32, s32);

void transition_scene_post_update_basic(void) {
    if (transition_scene_finished_flags.on != 0) {
        transition_scene_free_mobys();
        if (transition_scene_get_end_count() == 1) {
            pending_tip_show();
        }
        if (transition_scene_finished_flags.done == 0) {
            transition_scene_finished_flags.done = 1;
        }
    }
    screen_fade_update(level_load_state.x74, level_load_state.x80, 12, 12);
}
