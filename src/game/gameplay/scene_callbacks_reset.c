#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

void func_0043D918();                                 /* extern */
void callback_lists_clear();                                  /* extern */
extern s32 shadow_blob_count;

/* Clears the callback lists, resets a flag and calls func_0043D918 with 0. */
void scene_callbacks_reset(void) {
    callback_lists_clear();
    shadow_blob_count = 0;
    func_0043D918(0);
}
