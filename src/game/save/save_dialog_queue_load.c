#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern u8 language_setting[];
extern s32 save_dialog_selected_slot[];
extern s32 save_loaded_language;
extern void memcard_queue_load(s32 target);

/* Copies the byte at `language_setting` into `save_loaded_language`, passes the selected slot to `memcard_queue_load` and
   returns 0. */
s32 save_dialog_queue_load(void)
{
    s32 language = language_setting[0];
    s32 target = save_dialog_selected_slot[0];
    save_loaded_language = language;
    memcard_queue_load(target);
    return 0;
}
