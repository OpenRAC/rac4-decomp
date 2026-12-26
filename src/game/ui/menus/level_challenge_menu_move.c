#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

/* PAL reconstruction reviewed against the exact retail interval;
 * source-family reference: func_004CEF38. */
typedef struct {
    char p0[0x50];
    s32 row_count;
} UiList;
extern char challenge_menu_screens[];
extern s32 gui_context_current(void);
extern void ui_list_select_previous(void *);
extern void ui_list_select_next(void *);
extern s32 sound_play_by_index(s32, s32, void *);
extern s32 sound_update(void);

/* Changes the active selection and marks its record dirty. */
void level_challenge_menu_move(s32 a)
{
    char *p = challenge_menu_screens + gui_context_current() * 4156;
    UiList *q = (UiList *)(p + 3984);
    if (q->row_count >= 2) {
        if (a)
            ui_list_select_previous(q);
        else
            ui_list_select_next(q);
        sound_play_by_index(0, 0, 0);
        sound_update();
        *(s32 *)(p + 8) |= 6;
    }
}
