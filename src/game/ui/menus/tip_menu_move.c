#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    char p0[0x50];
    s32 row_count;
} UiList;
extern char tip_menu_screens[];
extern s32 gui_context_current(void);
extern void ui_list_select_previous(UiList *);
extern void ui_list_select_next(UiList *);
extern s32 sound_play_by_index(s32, s32, s32);
extern s32 sound_update(void);

/* Changes the active selection and marks its record dirty. */
void tip_menu_move(s32 a)
{
    char *p = tip_menu_screens + gui_context_current() * 640;
    UiList *q = (UiList *)(p + 0x210);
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
