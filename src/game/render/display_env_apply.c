/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

s32 gs_put_disp_env(s32);
extern s32 active_display_settings_short_view[];
#define D_21DA7C (D_21DA7C_[0])

/* Applies the current display environment. */
void display_env_apply(void) {
    gs_put_disp_env(active_display_settings_short);
}
