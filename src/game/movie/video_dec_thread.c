#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct {
    u8 *pixels;
    u8 *packets;
    s32 write;
    volatile s32 waiting; /* volatile: the vertical blank handler counts it down */
    s32 count;
} FrameQueue;

extern FrameQueue *movie_frame_queue;
extern void vi_buf_reset(u8 *ring);
extern void vo_buf_reset(FrameQueue *queue);
extern s32 video_dec_decode_stream(void *task);
extern s32 video_dec_set_state(u8 *decoder, s32 state);

/* The video decoder's thread: empties the input ring and the frame queue, decodes the stream, waits until every
 * queued frame has been shown and marks the decoder as finished. */
void video_dec_thread(u8 *decoder) {
    vi_buf_reset(decoder + 0x48);
    vo_buf_reset(movie_frame_queue);
    video_dec_decode_stream(decoder);
    while (movie_frame_queue->waiting != 0) {
    }
    video_dec_set_state(decoder, 3);
}
