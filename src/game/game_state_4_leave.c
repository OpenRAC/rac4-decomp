#include "common.h"
#include "object_record_lookup.h"
#include "names/core.h"
#include "names/game.h"

extern s32 snd_dispatch_callbacks(void);
extern void snd_queue_command_17(s32 arg0);
extern s32 game_state_is_pending(s32 arg0);
extern void music_request_stop(void);
extern void pad_clear_history(u8 *arg0);

/* Runs a setup step when `game_state_is_pending`(3) is zero, then calls the function pointer at offset 4 of the object from `class_vtable_get` */
void game_state_4_leave(void) {
    s32 *temp_v0;
    void (*temp_v0_2)(void);

    if (game_state_is_pending(3) == 0) {
        snd_queue_command_17(1);
        music_request_stop();
        snd_dispatch_callbacks();
    }
    pad_clear_history(0);
    temp_v0 = (s32 *)class_vtable_get(0x2120, 0, 0xC);
    if (temp_v0 != NULL) {
        temp_v0_2 = (void (*)(void))temp_v0[1];
        if (temp_v0_2 != NULL) {
            temp_v0_2();
        }
    }
}
