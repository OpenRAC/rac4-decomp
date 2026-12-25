#include "common.h"
#include "names/game.h"

extern s32 func_00157F98(void);
extern void sound_stream_update_all(void *, f32);
extern u8 D_355DC0[];
extern f32 D_0021DE04;

/* Asks every active voice stream to resume (flag 4); when `update_now` is set, also updates the
   streams and calls the sound driver once. */
void voice_streams_resume_all(s32 manager, s32 update_now) {
    u8 *slot = D_355DC0;
    u8 *end = D_355DC0 + 0xF0;
    do {
        if (slot[8] != 0) {
            slot[7] |= 4;
        }
        slot += 0x50;
    } while ((s32) slot < (s32) end);
    if (update_now != 0) {
        sound_stream_update_all((void *) manager, D_0021DE04);
        func_00157F98();
    }
}
