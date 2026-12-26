#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

/* The decoded-picture ring. The vertical-blank handler takes pictures out, so the counters are volatile. */
typedef struct {
    u8 *pixels;
    u8 *packets;
    volatile s32 next; /* volatile: the vertical blank interrupt handler */
    volatile s32 used; /* volatile: the vertical blank interrupt handler */
    s32 count;
} Video;

extern Video *movie_frame_queue;
extern s32 vi_buf_reset(void *);
extern void vo_buf_reset(Video *);
extern s32 video_dec_decode_stream(void *);
extern s32 video_dec_set_state(void *, s32);

s32 video_dec_thread(u8 *task)
{
    vi_buf_reset(task + 0x48);
    vo_buf_reset(movie_frame_queue);
    video_dec_decode_stream(task);
    while (movie_frame_queue->used != 0)
        ;
    return video_dec_set_state(task, 3);
}
