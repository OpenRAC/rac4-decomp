#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

extern void *mission_banner_get_screen(void);
extern void gui_id_base_clear(s32 *a0);
extern s32 gui_context_select();
extern s32 gui_context_current();
extern u8 mission_banner_open_count_short;

// Decrements the byte counter `mission_banner_open_count_short`; when it reaches zero, runs `mission_banner_get_screen`'s object through `gui_id_base_clear` under mode 4.
void mission_banner_close(void) {
    s32 saved;

    if (--mission_banner_open_count_short == 0) {
        saved = gui_context_current();
        gui_context_select(4);
        gui_id_base_clear(mission_banner_get_screen());
        gui_context_select(saved);
    }
}
