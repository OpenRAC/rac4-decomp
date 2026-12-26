#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
typedef struct {
    s32 state, pad, flags;
    char rest[0x150];
} State;
extern State picture_list_screens[];
extern s32 gui_context_current(void);
extern void ui_list_select_previous(void *), ui_list_select_next(void *);
extern s32 sound_play_by_index(s32, s32, void *);
extern s32 sound_update(void);
/* Moves the list selection of the current player's picture list screen when it has at least two
   rows (nonzero argument picks `ui_list_select_previous`, zero `ui_list_select_next`), plays the move sound and
   marks dirty bits 2 and 4. */
void picture_list_move(s32 forward)
{
    State *p = picture_list_screens + gui_context_current();
    char *context = (char *)p + 0xF0;
    if (*(s32 *)(context + 0x50) >= 2) {
        if (forward)
            ui_list_select_previous(context);
        else
            ui_list_select_next(context);
        sound_play_by_index(0, 0, 0);
        sound_update();
        p->flags |= 6;
    }
}
