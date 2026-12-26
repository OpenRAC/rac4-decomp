/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_15.h"
#include "names/pal/levels.h"

s32 overlay_voice_done();                            /* extern */
s32 func_00474368(s32, s32, s32);               /* extern */
s32 save_reset_keep_records();                        /* extern */
extern s32 D_0021E73C;
extern s32 is_multiplayer;
extern s32 local_play_mode;
extern s32 mission_complete_active;
s32 mission_complete_object = 0;
extern s32 D_00222600;

void mission_complete_apply_choice(s32 arg0) {
    s32 var_4;

    if (arg0 != 0) {
        save_reset_keep_records();
        func_00474368(mission_complete_object, 7, 4294967295);
    } else {
        var_4 = 1;
        if (is_multiplayer == 0) {
            var_4 = ((local_play_mode ^ 1) == 0) ? 0x15 : 1;
        }
        D_00222600 = var_4;
        D_0021E73C = 1;
        mission_complete_active = 0;
    }
    overlay_voice_done();
}