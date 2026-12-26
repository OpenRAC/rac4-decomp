#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

extern s32 memcard_screen_set_state(s32);
extern s32 memcard_state[];
extern s32 is_online_game;

s32 memcard_request_flags = 0;
void (*memcard_write_done_callback)(void) = 0;

/* Memory card screen handler: once the card job is idle, drops the save request and goes to
   state 24 on an error or card status, else to state 1, then runs the callback at `memcard_write_done_callback`. */
void memcard_screen_update_wait_save(void)
{
    if (memcard_state[113] != 2) {
        return;
    }
    if (memcard_state[115] >= 0) {
        return;
    }
    memcard_request_flags &= -3;
    if (memcard_state[117] != 0 || memcard_state[10] != 0) {
        if (is_online_game == 0) {
            if (memcard_state[121] != 0) {
                memcard_state[121] = 0;
            }
        }
        memcard_screen_set_state(24);
    } else {
        if (is_online_game == 0) {
            memcard_state[121] = 1;
        }
        memcard_screen_set_state(1);
    }
    if (memcard_write_done_callback != 0) {
        memcard_write_done_callback();
        memcard_write_done_callback = 0;
    }
}
