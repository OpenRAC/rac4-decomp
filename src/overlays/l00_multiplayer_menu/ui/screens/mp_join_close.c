/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/levels.h"

s32 func_0071BE80(s32);
s32 mp_preview_models_release();
s32 mp_screen_close_widgets();

/* Closes the player join screen: runs the base menu close and tears down the player previews. */
void mp_join_close(s32 menu) {
    mp_screen_close_widgets();
    func_0071BE80(menu);
    mp_preview_models_release();
}
