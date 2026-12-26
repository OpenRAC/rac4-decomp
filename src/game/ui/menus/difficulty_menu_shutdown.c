#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void asset_cache_release_handle(s32);
extern void difficulty_menu_release(void);
extern s32 gui_context_current(void);
extern u8 difficulty_menu_screens_short[];

// Reset the 0x1C-byte entry of `difficulty_menu_screens_short` for the index `gui_context_current` returns:
// clear +8, run `difficulty_menu_release`, and release (`asset_cache_release_handle`) and clear the
// handles at +0x14 and +0x18.
void difficulty_menu_shutdown(void) {
    u8 *object = difficulty_menu_screens_short + gui_context_current() * 0x1C;
    *(s32 *)(object + 8) = 0;
    difficulty_menu_release();
    if (*(s32 *)(object + 0x14) != 0) {
        asset_cache_release_handle(*(s32 *)(object + 0x14));
        *(s32 *)(object + 0x14) = 0;
    }
    if (*(s32 *)(object + 0x18) != 0) {
        asset_cache_release_handle(*(s32 *)(object + 0x18));
        *(s32 *)(object + 0x18) = 0;
    }
}
