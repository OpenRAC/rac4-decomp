#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

s32 memcard_queue_save(s32, s32);
extern s32 save_data_work_buffer_short_view[];
#define D_23AB18 (D_23AB18_[0])

/* Calls `memcard_queue_save` with `save_data_work_buffer_short` and -1 and returns 0. */
s32 save_dialog_queue_save(void) {
    memcard_queue_save(save_data_work_buffer_short, -1);
    return 0;
}
