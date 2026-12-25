#include "common.h"
#include "names/game.h"

typedef struct {
    u8 *pixels;
    u8 *packets;
    s32 write;
    volatile s32 waiting; /* volatile: the vertical blank handler counts it down */
    s32 count;
} FrameQueue;

extern FrameQueue *D_00221EA8;
extern void vi_buf_reset(u8 *ring);
extern void func_004F22C8(FrameQueue *queue);
extern s32 video_dec_decode_stream(void *task);
extern s32 video_dec_set_state(u8 *decoder, s32 state);

/* The video decoder's thread: empties the input ring and the frame queue, decodes the stream, waits until every
 * queued frame has been shown and marks the decoder as finished. */
void func_004F1E38(u8 *decoder) {
    vi_buf_reset(decoder + 0x48);
    func_004F22C8(D_00221EA8);
    video_dec_decode_stream(decoder);
    while (D_00221EA8->waiting != 0) {
    }
    video_dec_set_state(decoder, 3);
}
