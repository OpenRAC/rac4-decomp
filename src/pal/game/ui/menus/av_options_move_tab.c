#include "common.h"
#include "names/pal/game.h"

extern s32 gui_context_current_pal(void);
extern s32 index_step_apply(void *, s32, s32, void *, void *, void *);
extern void sound_play_by_index(s32, s32, s32);
extern void sound_update(void);
extern void av_options_tab_enabled(void);
extern void av_options_highlight_tab(void);
extern void av_options_show_selection(void);
typedef struct { s32 a; u8 b[0x10]; } Entry;
extern Entry D_0030A490[];

// Calls `index_step_apply` with the +0x4 field of the D_0030A490 entry picked by `gui_context_current_pal`, 7,
// arg0 and three handlers; when it returns non-zero, runs `sound_play_by_index`(0, 0, 0) and `sound_update`.
void av_options_move_tab(s32 arg0) {
    Entry *e = &D_0030A490[gui_context_current_pal()];
    if (index_step_apply(e->b, 7, arg0, (void *)av_options_highlight_tab, (void *)av_options_show_selection,
                      (void *)av_options_tab_enabled) != 0) {
        sound_play_by_index(0, 0, 0);
        sound_update();
    }
}
