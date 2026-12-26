#include "common.h"
#include "cpu.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 movie_frame_drop_pending;
extern s32 movie_frame_queue;
extern void vo_buf_dec_count(s32);

/* Vertical blank handler of the movie player: drops the oldest queued frame when one is pending. */
s32 movie_vblank_handler(void) {
    if (movie_frame_drop_pending != 0) {
        vo_buf_dec_count(movie_frame_queue);
        movie_frame_drop_pending = 0;
    }
    CpuSync();
    CpuEnableInt();
    return 0;
}
